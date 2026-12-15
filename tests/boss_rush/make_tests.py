"""Adapt real synthetic producer output to runtime rejection fixtures."""
import importlib.util
from pathlib import Path
import struct
import sys
import zlib

root, capture, out = map(Path, sys.argv[1:])
spec = importlib.util.spec_from_file_location("real_bank", root / "tools/boss_rush/bank.py")
real = importlib.util.module_from_spec(spec)
spec.loader.exec_module(real)
(capture / "producer.sha256").write_text(real.fingerprint(root).hex() + "\n")
data = real.pack(root, capture, partial=True)
assert real.verify(root, data, partial=True) == 11
header = bytearray(data[:real.HEADER.size])
table, blobs = bytearray(), bytearray()
starting = len(header) + 11 * real.ROW.size
# Test production decoder and matching against a deliberately malformed embedded bank,
# bypassing the build-side verifier only for the test.
for i in range(11):
    row = list(real.ROW.unpack_from(data, len(header) + i * real.ROW.size))
    offset, count = row[-2:]
    compressed = data[offset:offset+count]
    decoded = bytearray(zlib.decompress(compressed, wbits=-15))
    stage = row[1]
    if stage == 1:
        compressed = b'\x07'  # Reserved DEFLATE block.
    if stage == 2:
        decoded[-1] ^= 1  # Valid stream, invalid checksum.
        z = zlib.compressobj(9, wbits=-15)
        compressed = z.compress(decoded) + z.flush()
    if stage == 4:
        struct.pack_into("<I", decoded, 12, 0)  # Wrong inner stage, recompute checksum.
        struct.pack_into("<I", decoded, 40, real.checksum(decoded))
        z = zlib.compressobj(9, wbits=-15)
        compressed = z.compress(decoded) + z.flush()
    row[-2] = 0xFFFF_FFF0 if stage == 3 else starting + len(blobs)
    row[-1] = len(compressed)
    table.extend(real.ROW.pack(*row)); blobs.extend(compressed)
real.emit_c(bytes(header + table + blobs), out / "bank.c")
struct.pack_into("<I", header, 12, 0xFFFF_FFF0)
real.emit_c(bytes(header + table + blobs), out / "bad_header.c")
print("PASS: producer fingerprint and all eleven synthetic arenas passed build-time verification before mutation.")
