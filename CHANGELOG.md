# Changelog

## v1.4 (2026-04-28)

**Breaking change: on-disk format is incompatible with files created by v1.0–v1.3.**
The `SUB_VER` field in the file header has been incremented to 4; `kopen` returns
`K_VER` when it encounters an older file.

### Changes

- **Portable fixed-width types** — replaced all `long` with `int64_t` (file offsets)
  and `int32_t` (counts, lengths, version fields). Files are now identical on LP32
  and LP64 platforms (though still host-endian; see Known Issues).
- **Thread safety** — eliminated all global and file-scope mutable state from the
  B-tree layer. Per-operation page buffers now live in a stack-allocated `bt_ctx_t`
  struct passed through the recursive call chain. Concurrent operations on different
  units are safe without any locking by the caller.
- **Error handler hook** — added `db3_set_error_handler(fn)` so callers can replace
  the default `abort()` on fatal I/O errors.
- **C11 build system** — replaced recursive `make` with CMake (≥ 3.16). Adds CI
  (GitHub Actions, Ubuntu + macOS), `pkg-config` support, and `cmake --install`.
- **Test suite** — added `testing/test_suite.c` with 19 test cases covering kopen,
  kinsert/kread/kwrite, knext/kprev ordering, kdelete, multi-key indexes, and
  stress tests (300-record bulk insert/delete/re-insert in forward and reverse order).

### Known issues

- **Host-endian on-disk format** — integer fields are written in the native byte
  order of the creating host. Database files are not portable between little-endian
  and big-endian machines. This is a pre-existing limitation; a future release may
  add a portable wire format.

---

## v1.0–v1.3 (2006)

Original release. B-tree, free-space manager, and multi-key file layers.
Recursive `make` build. UNIX target; Windows code present but unsupported.
