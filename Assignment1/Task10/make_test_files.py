#!/usr/bin/env python3
from pathlib import Path

# Generate deterministic test files used in the Task 10 measurements.
cases = [
    (4096, "4k.txt", 117),
    (65536, "64k.txt", 1872),
    (1048576, "1m.txt", 29959),
]
for size, name, line_count in cases:
    data = bytearray(b"x" * size)
    for i in range(line_count):
        data[(i * size) // line_count] = 10
    Path(name).write_bytes(data)
    print(f"{name}: {size} bytes, {line_count} newline characters")
