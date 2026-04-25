# DB3 — Database Library

A C database library providing dynamic free space management, B-Trees, and a multi-keyed record-based database. The API is modelled after the Sculptor database system.

## Overview

DB3 layers three subsystems:

1. **Free space manager** (`free/`) — manages a pool of variable-size free blocks on disk, allowing dynamic record allocation and reclaim.
2. **B-Tree** (`btree/`) — balanced tree index supporting insert, delete, seek, traverse, and key comparison operations.
3. **Multi-key file** (`mkf/`) — record database built on top of the B-Tree and free space manager. Supports multiple keys per record, locking, and cursor-based traversal (next/prev/seek).

A prototype text database (`text/`) is also included.

## Source structure

```
db3.h          public header
free/          free space manager
btree/         B-Tree implementation
mkf/           multi-key record file
text/          text database prototype
testing/       test programs (bttest, compress, ml_*)
```

## Building

```sh
make
```

Target OS is UNIX. Windows code is present but untested. See `LICENSE` for licensing terms.
