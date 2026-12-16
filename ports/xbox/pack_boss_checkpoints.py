#!/usr/bin/env python3
"""Build the private original-Xbox checkpoint bank from captured SRW4 files."""
import argparse
import os
from pathlib import Path
import struct
import tempfile
import zlib

STATE_SIZE = 63_796
RELEASE_ASSETS = 0xF49704C7  # snapshot ABI and EAC asset layout used here
HEADER = struct.Struct("<4sIII")
ROW = struct.Struct("<9I")
LIVE_ONLY = [
    (0x104018, 8), (0x104020, 48), (0x104054, 28), (0x104120, 4),
    (0x104190, 4), (0x1041A0, 1), (0x1041A4, 4), (0x10430C, 4),
    (0x104310, 1), (0x104380, 1), (0x104390, 2), (0x104393, 2),
    (0x104400, 80), (0x1044C0, 128), (0x104700, 60), (0x104A00, 1024),
]
LIVE_ONLY += [(base + off, size) for base in range(0x104200, 0x104300, 0x40)
              for off, size in ((0, 1), (2, 10))]


def fnv(data):
    h = 2166136261
    for byte in data[:36] + data[40:]:
        h = ((h ^ byte) * 16777619) & 0xFFFFFFFF
    return h


def physical(logical, size):
    # Work RAM is reversed in the machine struct and starts at byte 40.
    return 40 + 0x4000 - size - ((logical - 0x104000) & 0x3FFF)


def encoded_riders(seats):
    return sum(seat << (8 * seat) for seat in range(4) if seats & (1 << seat))


def read_state(path):
    raw = bytearray(path.read_bytes())
    if len(raw) != STATE_SIZE:
        raise ValueError(f"{path}: expected {STATE_SIZE} byte Xbox checkpoint")
    magic, size, assets, stage, loop, seats, riders, rank, region, checksum = struct.unpack_from("<4s9I", raw)
    if magic != b"SRW4" or size != len(raw) or checksum != fnv(raw):
        raise ValueError(f"{path}: wrong schema, length, or checksum")
    if not (assets == RELEASE_ASSETS and stage < 8 and loop == 0 and 1 <= seats <= 15
            and riders == encoded_riders(seats) and 1 <= rank <= 8 and region == 0):
        raise ValueError(f"{path}: not a normal first-loop EAC Boss Rush key")
    if raw[physical(0x10439E, 1)] != 0 or any(raw[-92:-88]):
        raise ValueError(f"{path}: capture must use an unflipped screen and exclude live stack pointer")
    for logical, count in LIVE_ONLY:
        at = physical(logical, count)
        raw[at:at + count] = bytes(count)
    struct.pack_into("<I", raw, 36, fnv(raw))
    comp = zlib.compressobj(level=9, wbits=-15)
    return (assets, stage, loop, seats, riders, rank, region), comp.compress(raw) + comp.flush()


def pack(source, allow_partial=False):
    entries = {}
    for path in sorted(source.glob("ssr-br*.dat")):
        key, blob = read_state(path)
        if key in entries:
            raise ValueError(f"{path}: duplicate key {key}")
        entries[key] = blob
    if not entries:
        raise ValueError(f"{source}: no checkpoint files found")
    expected = {(RELEASE_ASSETS, stage, 0, seats, encoded_riders(seats), rank, 0)
                for stage in range(8) for seats in range(1, 16) for rank in range(1, 9)}
    missing = expected - entries.keys()
    if missing and not allow_partial:
        raise ValueError(f"Missing {len(missing)} of {len(expected)} stock checkpoints; first missing key: {min(missing)}")
    offset = HEADER.size + ROW.size * len(entries)
    table, payload = bytearray(), bytearray()
    for key, blob in sorted(entries.items()):
        table.extend(ROW.pack(*key, offset + len(payload), len(blob)))
        payload.extend(blob)
    return HEADER.pack(b"SRBT", 1, STATE_SIZE, len(entries)) + table + payload


def write_if_changed(path, data):
    if path.exists() and path.read_bytes() == data:
        return
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(dir=path.parent, delete=False) as f:
        tmp = Path(f.name)
        f.write(data)
    try:
        os.replace(tmp, path)
    finally:
        tmp.unlink(missing_ok=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    where = parser.add_mutually_exclusive_group(required=True)
    where.add_argument("--source", type=Path)
    where.add_argument("--local-only", action="store_true")
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--allow-partial", action="store_true", help="developer builds only")
    args = parser.parse_args()
    try:
        data = (HEADER.pack(b"SRBT", 1, STATE_SIZE, 0) if args.local_only
                else pack(args.source, args.allow_partial))
        write_if_changed(args.output, data)
    except (OSError, ValueError) as exc:
        parser.error(str(exc))
    count = HEADER.unpack_from(data)[-1]
    print(f"Xbox Boss Rush bank: {count} entries, {len(data):,} bytes"
          + (" (developer build; cold fallback remains)" if count != 960 else ""))


if __name__ == "__main__":
    main()
