# DB3 Architecture

## Overview

DB3 is a three-layer C library for keyed record storage on disk. Each layer is independent and can be used directly.

```
┌────────────────────────────────────────┐
│  mkf/   Multi-key record file (k*)     │  ← primary public API
├────────────────────────────────────────┤
│  btree/ B-tree index (bt_*)            │
│  free/  Free-space manager (fr_*)      │
├────────────────────────────────────────┤
│  POSIX fd / lseek / read / write       │
└────────────────────────────────────────┘
```

The `text/` module (`tx_*`) is a self-contained variable-length string store layered on top of `free/`; it is not integrated with `mkf/`.

---

## Layer 1 — Free-space manager (`free/`)

### Responsibility

Allocates and reclaims fixed-size blocks within a raw file. Every byte in an `mkf` or standalone B-tree file, including B-tree pages and data records, is obtained through this allocator.

### File header (`info_t`)

The first `sizeof(info_t)` bytes of every managed file hold the free-list head:

```c
struct info_t {
    int64_t  next;   /* file offset of first free block (0 = empty list) */
    uint32_t size;   /* size of that block in bytes */
};
```

`fr_zero()` returns `sizeof(info_t)` — the offset at which useful content begins.

### Allocation (`fr_find`)

1. Walk the singly-linked free list looking for a block `>= blen` bytes.
2. If found, unlink it and return its offset.
3. If not found, `lseek` to end-of-file, zero-fill `blen` bytes with `fr_fill`, and return that offset.

There is no coalescing of adjacent free blocks; the free list is a simple first-fit chain.

### Deallocation (`fr_free`)

Reads the free-list head, writes the freed block's header into the block itself (recording the list's previous `next` and the block size), then writes the block's offset back as the new head — prepending to the list.

### Key constraints

- Minimum block size: `sizeof(info_t)` (12 bytes on all platforms).
- Block size is stored as `uint32_t`; maximum block ≈ 4 GB.
- The free list is not sorted; re-use order is LIFO.

---

## Layer 2 — B-tree index (`btree/`)

### Responsibility

Maintains a sorted index mapping fixed-size keys to `int64_t` data offsets. Each B-tree is stored in a shared file alongside the free-space manager header.

### On-disk structures

**B-tree header** (`bt_head_t`, stored at `bh_off` returned by `bt_create`):

```c
struct bt_head_t {
    int     ksize;   /* key size in bytes */
    int64_t root;    /* file offset of root page (0 = empty tree) */
};
```

**Page** (`indx_t` / `page_t`):

```c
struct indx_t {
    int     n_page;              /* number of keys currently on this page */
    int64_t p0;                  /* offset of leftmost child page */
    item_t  e[2 * MN_PAGE];     /* items (key pointer + right-child + data offset) */
    char    key[2 * MN_PAGE * KF_MXKYLN]; /* packed key storage */
};

struct item_t {
    int64_t p;       /* offset of child page to the right of this key */
    int64_t offset;  /* data record offset for this key */
};
```

`MN_PAGE = 5`, so each page holds 2–10 keys (1–10 on the root). Pages are variable-size on disk: `PAGE_SZ(ksize)` trims the unused tail of the key array.

### Algorithm

Standard order-5 B-tree (not B+): every node holds both keys and data pointers. Internal nodes are not distinguished from leaf nodes in the on-disk format.

- **Insert** (`bt_insert`): descend via `bt_search`; if full, split and propagate up. Returns `B_SPLIT (-1)` on propagation.
- **Delete** (`bt_delete` → `bt_del`): find and remove the key; if underflow, call `bt_underflow` which borrows from a sibling or merges.
- **Seek** (`bt_eqkey`, `bt_gtkey`, `bt_ltkey`): return the data offset for equal/next-greater/next-smaller key.
- **Traverse** (`bt_traverse`): in-order walk, calling a callback `fn(fd, offset)` for each leaf (used by `ktraverse`).

Key comparison uses `bt_keycmp` — a plain `memcmp` of `ksize` bytes.

### Thread safety (`bt_ctx_t`)

All mutable per-operation page buffers live in a stack-allocated `bt_ctx_t`:

```c
struct bt_ctx_t {
    page_t    a, b, c, p;   /* scratch pages for current operation */
    bt_head_t head;
};
```

Each public entry point (`bt_insert`, `bt_delete`, `bt_eqkey`, etc.) declares `bt_ctx_t ctx = {0};` on its stack and passes `&ctx` down through every recursive helper. No global or thread-local mutable state exists in this layer.

**Consequence**: two threads may call B-tree operations on *different* file descriptors (different databases) concurrently without locking. Operations on the *same* file descriptor are not safe to call concurrently — the caller must serialize them.

---

## Layer 3 — Multi-key record file (`mkf/`)

### Responsibility

Provides the application-level record database: fixed-length records, up to 5 independent B-tree indexes (keys), cursor-based traversal, and optional POSIX advisory locking.

### Unit table

Up to `MXUNITS = 17` databases may be open simultaneously. Each is identified by an integer *unit number* (0–16) passed to every `k*` function. The unit table entry (`_KF_UNITS`) holds the file descriptor, open mode, schema, current cursor offset, and lock state.

### File layout

```
Offset 0                : info_t          free-space header (12 bytes)
Offset fr_zero()        : version_t       format version (8 bytes: VERSION=1, SUB_VER=4)
Offset fr_zero()+8      : _DATAHEAD       schema (reclen, keys, keylen[5], bh_off[5])
                        : bt_head_t × N   one B-tree header per key (allocated via fr_find)
                        : pages + records dynamically allocated by free-space manager
```

`_DATAHEAD` is written once at `kopen(KF_CREAT)` and read back at `kopen(KF_READ|KF_UPDT)`. It is stored in host-endian byte order; files are not portable across architectures with different endianness.

### Record layout (data block)

Each data record stored by `kinsert` consists of:

```
[ key0 | key1 | ... | keyN-1 | application data ]
```

Total length: `kf_keysz(unit, KEYS) + RLEN` bytes. `kf_keysz` sums `keylen[0..keyno-1]`, so key N starts at byte `kf_keysz(unit, N)`. The application `buff` pointer passed to `kinsert`/`kread`/`kwrite` covers the full record including all key copies; the caller must lay out keys at the correct offsets (use `KEY(buf, n)` macro or compute manually).

### Cursor model

Each unit has a single current-record cursor (`OFFSET`). Functions that advance the cursor:

| Function     | Effect                                               |
|--------------|------------------------------------------------------|
| `kread`      | Seek to exact key match; sets cursor                 |
| `kseekkey`   | Seek without reading data                            |
| `knext`      | Move to next key in B-tree order; read record        |
| `kprev`      | Move to previous key in B-tree order; read record    |
| `knextkey`   | Advance key only (no data read)                      |
| `kinsert`    | Set cursor to newly inserted record                  |
| `kdelete`    | Clears cursor                                        |
| `kwrite`     | Rewrite data at current cursor                       |

`ktry*` variants return `K_NRS` instead of calling `ErrorMsg` when no record is selected.

### Locking (UNIX only)

When compiled with `-DUNIX`, `kread`, `knext`, `kprev` and similar functions acquire a POSIX advisory read lock (`RDLK`) on the index and a write lock on the data record. `kunlock` releases the data lock. The index lock is released at the end of each operation.

---

## Text module (`text/`)

Variable-length string store layered on `free/`. Each string occupies a free-space block: a 4-byte length prefix followed by the string bytes. `tx_write` allocates a new block (or reuses `offset` if non-zero), `tx_read` reads it, `tx_free` returns it to the free list. Not integrated with `mkf/` — suitable for storing variable-length payloads alongside an `mkf` file using the same fd.

---

## Key constraints and invariants

| Constraint              | Value / rule                                        |
|-------------------------|-----------------------------------------------------|
| Max open units          | 17 (`MXUNITS`)                                      |
| Max keys per file       | 5 (`KF_MXKY`)                                       |
| Max key length          | 128 bytes (`KF_MXKYLN`)                             |
| B-tree page order       | 5 (2–10 keys per page)                              |
| On-disk integer width   | `int64_t` offsets, `int32_t` counts/sizes           |
| Byte order              | Host-endian (files are not cross-platform)          |
| Thread safety           | Safe across different units; serialize same unit    |
| Error handling          | Fatal I/O errors call `_db3_fatal` (abort by default); override with `db3_set_error_handler` |
| File format version     | `VERSION=1`, `SUB_VER=4`                            |

---

## Data flow: `kinsert`

```
kinsert(unit, key_buf, data_buf)
  → allocate data block:  fr_find(DB, KTOTLEN + RLEN)  → offset
  → write key+data:       fr_write(DB, offset, buf, KTOTLEN + RLEN)
  → for each key i:       bt_insert(DB, BH_OFF(i), KEY(buf, i), &offset)
                            → bt_search: find insert position (uses ctx.a, ctx.b)
                            → if split: bt_create new page, propagate up
  → set OFFSET = offset
```

## Data flow: `knext`

```
knext(unit, keyno, key_buf, data_buf)
  → kf_indxlk(unit, RDLK)            [UNIX only]
  → bt_gtkey(DB, BH_OFF(keyno), key_buf, &offset)
      → eqkey / gtkey recurse using ctx.a
      → returns file offset of matching record
  → kf_datalk(unit, data_buf, WRLK, offset)
      → fr_read record into data_buf
      → apply advisory lock            [UNIX only]
  → copy key portion back into key_buf
  → set OFFSET = offset
```
