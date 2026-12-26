# Task 09 – Memory Hierarchy and I/O Systems

## 1. Memory hierarchy

The hierarchy places small, fast storage close to the CPU and larger, slower storage farther away. Typical values vary by processor, device and workload; these are order-of-magnitude examples, not measurements from the metro equipment.

| Level | Typical access time | Typical capacity | Metro use |
|---|---:|---:|---|
| CPU registers | below 1 ns | bytes to a few KB per core | Current sensor values and calculations |
| L1/L2/L3 cache | about 1–20 ns | KB to tens of MB | Frequently used control code and timetable indexes |
| Main memory (RAM) | about 50–100 ns | GBs | Active timetable, train positions and working buffers |
| SSD | about 50–200 µs | hundreds of GB to TB | Transaction databases and recent CCTV segments |
| HDD | about 5–15 ms | TBs | Long-term CCTV archive |
| Network storage | about 0.5 ms to tens of ms | scalable | Replicated records, backups and shared analytics |

## 2. Data placement

- **Timetable and station information:** Keep the active timetable and indexes in RAM, with frequently accessed portions in CPU cache. Persist authoritative updates to replicated SSD-backed storage.
- **CCTV recordings:** Capture into RAM ring buffers, then transfer large blocks to SSD using DMA. Move older recordings to HDD or network storage according to retention policy.
- **Smart-card transactions:** Keep a small active cache in RAM, but commit transactions to durable, replicated storage. Use encryption, access control and audit logs.
- **Brake-sensor readings:** Process immediately in the train-control unit's local RAM/registers. Safety decisions must not depend on network storage. Keep a bounded local event log for later diagnostics.

## 3. Programmed I/O, interrupt-driven I/O and DMA

- **Programmed I/O (polling):** The CPU repeatedly checks device status and transfers data. It is simple but wastes CPU cycles when a device is not ready.
- **Interrupt-driven I/O:** A device interrupts the CPU when it needs service. This avoids continuous polling, but frequent interrupts can create overhead.
- **Direct Memory Access (DMA):** The CPU configures a transfer and the DMA controller moves a block between a device and memory. The CPU is interrupted when the transfer completes or needs attention.

**CCTV recorder choice:** DMA with large buffers is preferred because video is a high-volume stream. It reduces per-byte CPU work. Use a ring or double-buffer design so one buffer can be filled while another is written. The CPU still handles setup, completion, errors and metadata.

## 4. Effect of caching on timetable look-ups

A cache hit avoids a slower memory access. Frequently requested timetable records and indexes should therefore be cached. Cache invalidation must be controlled: when the timetable changes, old cached entries must be invalidated or versioned so displays do not show stale departures.

## 5. Completed C program – average access time

The required formula is:

`T = h_1t_1 + (1-h_1)[h_2t_2+(1-h_2)t_3]`

The program is in `avg_access.c`. Compile and run:

```bash
gcc -std=c11 -Wall -Wextra -O2 avg_access.c -o avg_access
./avg_access
```

### Observed output

```text
case A: cache 90.0%, memory 99.00% -> 110.800 ns
case B: cache 98.0%, memory 99.90% -> 4.978 ns
case C: cache 99.0%, memory 99.99% -> 2.090 ns
```

Case A's SSD misses dominate the average because an SSD access (100,000 ns) is much slower than cache or RAM. Under case A's hit ratios, increasing the cache hit ratio by 1 percentage point reduces the expected time by approximately 10.98 ns. Increasing the memory hit ratio by 0.1 percentage point reduces it by approximately 9.99 ns. Thus, for these parameters, the cache improvement is slightly more valuable. Cases B and C show that improving both hit ratios sharply lowers average access time.

## 6. Alternative: interrupt-driven copy versus DMA for a 2 GB recording

The question says 2 GB. Using decimal units (1 GB = 1,000,000,000 bytes):

- Number of 4-byte words and interrupts = 2,000,000,000 / 4 = **500,000,000 interrupts**.
- CPU time = 500,000,000 × 2 µs = **1,000 seconds**, or 16 minutes 40 seconds of CPU service time.

If the intended size is 2 GiB (binary units), the values are 536,870,912 interrupts and 1,073.741824 seconds (about 17.9 minutes). Either interpretation produces an impractical interrupt load for a CCTV stream.

DMA instead uses a small number of block-completion interrupts. Both approaches need memory buffers: interrupt-driven transfer needs a destination buffer and per-word servicing; DMA needs DMA-capable ring/double buffers and descriptors, with alignment and cache-coherency handled by the driver. DMA uses more efficient block transfers and leaves the CPU available for analytics and control.

## Conclusion

Use a hierarchy-aware design: keep time-critical brake data local, cache active timetable data, persist transactions durably, and use DMA plus buffered storage for CCTV. Network storage is suitable for replication and archives, not as the real-time brake-control path.
