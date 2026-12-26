#!/bin/sh
set -eu
python3 - <<'PY'
from pathlib import Path
pattern = b"Smart metro rail network test line\n"
for size, name in ((4096, "4k.txt"), (65536, "64k.txt"), (1048576, "1m.txt")):
    data = (pattern * ((size + len(pattern) - 1) // len(pattern)))[:size]
    Path(name).write_bytes(data)
    print(f"created {name}: {len(data)} bytes")
PY
