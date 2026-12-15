#!/usr/bin/env python3
"""Generate and check a deliberately damaged bank using synthetic host capture only."""
import importlib.util
import pathlib
import struct
import sys
import zlib

module_path, capture_dir, destination = map(pathlib.Path, sys.argv[1:])
spec = importlib.util.spec_from_file_location("packer", module_path)
packer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(packer)
files = sorted(capture_dir.glob("ssr-br*.dat"))
assert len(files) == 8
# Simulate legacy donor blobs with unsanitized live-only bytes.
for capture in files:
    contents = bytearray(capture.read_bytes())
    for logical, size in packer.LIVE_ONLY:
        start = packer.physical(logical, size)
        assert not any(contents[start:start + size]), (capture.name, hex(logical))
        contents[start:start + size] = bytes([0x5A]) * size
    struct.pack_into("<I", contents, 36, packer.fnv(contents))
    capture.write_bytes(contents)
try:
    packer.pack(capture_dir)
except ValueError as e:
    assert "Missing 952 of 960" in str(e), str(e)
else:
    raise AssertionError("Full stock bank incorrectly accepted eight captures")

bank = packer.pack(capture_dir, allow_partial=True)
header = packer.HEADER.unpack_from(bank)
assert header == (b"SRBT", 1, 63796, 8), header
base = packer.HEADER.size
rows = []
for i in range(8):
    row = list(packer.ROW.unpack_from(bank, base + i * packer.ROW.size))
    assets, stage, loop, seats, characters, rank, region, offset, length = row
    assert (assets, stage, loop, seats, characters, rank, region) == (0xF49704C7, i, 0, 15, 0x03020100, 1, 0)
    compressed = bank[offset:offset + length]
    expanded = bytearray(zlib.decompress(compressed, wbits=-15))
    for logical, size in packer.LIVE_ONLY:
        start = packer.physical(logical, size)
        assert not any(expanded[start:start + size]), (i, hex(logical))
    assert struct.unpack_from("<I", expanded, 36)[0] == packer.fnv(expanded)
    if i == 1:
        compressed = b"\x07"  # deflate BTYPE=3 is reserved
    if i == 2:
        expanded[-1] ^= 1  # checksum mismatch in a decodable entry
        compressed = zlib.compress(expanded, wbits=-15)
    if i == 4:
        struct.pack_into("<I", expanded, 12, 0)  # wrong inner stage, valid checksum
        struct.pack_into("<I", expanded, 36, packer.fnv(expanded))
        compressed = zlib.compress(expanded, wbits=-15)
    rows.append((row, compressed))
offset = base + len(rows) * packer.ROW.size
index, payload = bytearray(), bytearray()
for i, (row, compressed) in enumerate(rows):
    row[-2] = 0xFFFF_FFF0 if i == 3 else offset + len(payload)
    row[-1] = len(compressed)
    index.extend(packer.ROW.pack(*row))
    payload.extend(compressed)
destination.write_bytes(bank[:base] + index + payload)
print("PASS: packer excludes live donor bytes, validates/rebuilds checksums, and refuses incomplete stock matrix")
