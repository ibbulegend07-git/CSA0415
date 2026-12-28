# Task06

Completed read()/write() copy program. For a 10,000-byte input, counting the final EOF read gives 10,001 calls at 1 byte, 21 calls at 512 bytes and 4 calls at 4096 bytes. The 64 MiB timing experiment (three runs) had median times 0.042986 s (4 KiB), 0.023841 s (64 KiB) and 0.016385 s (1 MiB). See src/copy.c and evidence/measurements.txt.

Full discussion: [CO1 report](../CO1-Operating-Systems/REPORT.md).
