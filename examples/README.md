# Examples

These files demonstrate bulk-loading a multi-key file (`ml_*`) and simple
run-length compression (`compress.c`). They predate the CMake build and are
not wired into the build system — they exist as reference code.

| File           | Description                                  |
|----------------|----------------------------------------------|
| `ml_bulk.c`    | Bulk insert into a multi-key file            |
| `ml_input.c`   | Input parsing for the bulk loader            |
| `ml_outpu.c`   | Output/reporting for the bulk loader         |
| `ml.h`         | Shared header for the ml_* files             |
| `compress.c`   | Simple RLE compression used with the loader  |
