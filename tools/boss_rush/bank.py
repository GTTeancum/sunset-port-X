#!/usr/bin/env python3
"""Pack private SRW6 captures, or turn a checked bank into portable C data."""
import argparse
import hashlib
from pathlib import Path
import struct
import zlib

STATE_SIZE = 64710
HEADER = struct.Struct("<4sIII32s")
ROW = struct.Struct("<10I")
RAW = struct.Struct("<4s10I")


def fingerprint(root):
    """Do not silently reuse captures after gameplay or machine sources change."""
    paths = sorted(p for folder in ("src", "console", "runtime")
                   for p in (root / folder).rglob("*") if p.suffix in (".c", ".h"))
    digest = hashlib.sha256()
    for path in paths:
        # Normalize text line endings so Git's Windows checkout setting is irrelevant.
        digest.update(path.relative_to(root).as_posix().encode() + b"\0")
        digest.update(hashlib.sha256(path.read_bytes().replace(b"\r\n", b"\n")).digest())
    return digest.digest()


def checksum(state):
    h = 2166136261
    for byte in state[:40] + state[44:]:
        h = ((h ^ byte) * 16777619) & 0xffffffff
    return h


def checked_key(state):
    if len(state) != STATE_SIZE:
        raise ValueError("Wrong checkpoint length")
    magic, size, assets, stage, loop, seats, riders, rank, region, wide, check = RAW.unpack_from(state)
    normal = sum(i << (8 * i) for i in range(4) if seats & (1 << i))
    if not (magic == b"SRW6" and size == STATE_SIZE and assets and stage < 8 and loop == 0
            and 1 <= seats <= 15 and riders == normal and 1 <= rank <= 8 and region == 0 and wide < 4):
        raise ValueError("Wrong schema or non-EAC first-loop arena key")
    if any(state[-1004:-1000]) or checksum(state) != check:
        raise ValueError("Checkpoint checksum or stack marker is invalid")
    return assets, stage, loop, seats, riders, rank, region, wide


def coverage(keys, partial):
    if not keys or len({key[0] for key in keys}) != 1:
        raise ValueError("Require one consistent loaded asset identity")
    widths = {key[-1] for key in keys}
    if not partial and (widths != set(range(4)) or len(keys) != 3840):
        raise ValueError(f"Require 3840 EAC keys across all four screen widths, found {len(keys)}")


def pack(root, source, partial=False):
    producer = fingerprint(root)
    if (source / "producer.sha256").read_text().strip() != producer.hex():
        raise ValueError("Captures were generated from a different source revision")
    rows = {}
    for path in sorted(source.glob("*.arena")):
        raw = path.read_bytes()
        key = checked_key(raw)
        if key in rows:
            raise ValueError(f"Duplicate checkpoint: {path.name}")
        z = zlib.compressobj(9, wbits=-15)
        rows[key] = z.compress(raw) + z.flush()
    coverage(rows.keys(), partial)
    offset = HEADER.size + ROW.size * len(rows)
    table, blobs = bytearray(), bytearray()
    for key, compressed in sorted(rows.items()):
        table.extend(ROW.pack(*key, offset + len(blobs), len(compressed)))
        blobs.extend(compressed)
    return HEADER.pack(b"SRBP", 1, STATE_SIZE, len(rows), producer) + table + blobs


def verify(root, bank, partial=False):
    if len(bank) < HEADER.size or len(bank) > 64 * 1024 * 1024:
        raise ValueError("Invalid bank size")
    magic, version, length, count, producer = HEADER.unpack_from(bank)
    if (magic, version, length, producer) != (b"SRBP", 1, STATE_SIZE, fingerprint(root)):
        raise ValueError("Invalid bank format or incompatible source revision")
    cursor = HEADER.size + count * ROW.size
    if not 1 <= count <= 3840 or cursor > len(bank):
        raise ValueError("Invalid index size")
    keys = []
    for i in range(count):
        *k, offset, size = ROW.unpack_from(bank, HEADER.size + i * ROW.size)
        if offset != cursor or not size or cursor + size > len(bank):
            raise ValueError("Invalid compressed offsets")
        z = zlib.decompressobj(wbits=-15)
        state = z.decompress(bank[offset:offset + size], STATE_SIZE + 1)
        if not z.eof or z.unused_data or z.unconsumed_tail or tuple(k) != checked_key(state):
            raise ValueError("Bad compressed checkpoint or index key")
        keys.append(tuple(k))
        cursor += size
    if cursor != len(bank) or keys != sorted(set(keys)):
        raise ValueError("Index has missing, unsorted, duplicate or surplus data")
    coverage(keys, partial)
    return count


def emit_c(bank, path):
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("w", encoding="ascii") as out:
        out.write("#include <stddef.h>\n#include <stdint.h>\n"
                  "const uint8_t ssriders_boss_bank[] = {\n")
        for i in range(0, len(bank), 24):
            out.write("  " + ",".join(f"0x{x:02x}" for x in bank[i:i + 24]) + ",\n")
        out.write("};\nconst size_t ssriders_boss_bank_size = sizeof(ssriders_boss_bank);\n")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--root", required=True, type=Path)
    p.add_argument("--test-partial", action="store_true")
    modes = p.add_subparsers(dest="mode", required=True)
    stamp = modes.add_parser("stamp")
    stamp.add_argument("output", type=Path)
    for mode in ("pack", "embed"):
        m = modes.add_parser(mode)
        m.add_argument("source", type=Path)
        m.add_argument("output", type=Path)
    a = p.parse_args()
    try:
        if a.mode == "stamp":
            a.output.write_text(fingerprint(a.root).hex() + "\n", encoding="ascii")
        elif a.mode == "pack":
            data = pack(a.root, a.source, a.test_partial)
            a.output.write_bytes(data)
            print(f"Packed {HEADER.unpack_from(data)[3]} Boss Rush arenas ({len(data):,} bytes)")
        else:
            data = a.source.read_bytes()
            count = verify(a.root, data, a.test_partial)
            emit_c(data, a.output)
            print(f"Validated {count} Boss Rush arenas")
    except (OSError, ValueError, struct.error, zlib.error) as e:
        p.error(str(e))


if __name__ == "__main__":
    main()
