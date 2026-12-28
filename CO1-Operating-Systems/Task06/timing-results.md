# Task 6 / Task 10 copy timing

A 64 MiB file was copied three times per buffer size. Median elapsed times:

| Buffer | read() calls | write() calls | Median elapsed |
|---|---:|---:|---:|
| 4 KiB | 16,385 | 16,384 | 0.042986 s |
| 64 KiB | 1,025 | 1,024 | 0.023841 s |
| 1 MiB | 65 | 64 | 0.016385 s |

The file was page-cached. 1 MiB was fastest in this sandbox test; production sizing should be checked with the actual storage and workload.
