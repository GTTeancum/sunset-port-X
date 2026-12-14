#!/usr/bin/env python3
"""Package a user-supplied icon in a new NXDK XBE (requires Pillow 11.2+).

Uses the dashboard XPR0 layout and inserted-file section convention validated
by Perfect Dark X's NXDK_ICON.MD. Never changes the source XBE or title ID.
Only give this tool local artwork you are entitled to use.
"""

import argparse
import hashlib
from io import BytesIO
from pathlib import Path
import struct

from PIL import Image, ImageOps

SECTION = struct.Struct("<9I20s")
TITLE_SECTIONS = (b"$$XTINFO", b"$$XTIMAGE", b"$$XSIMAGE")


def aligned(n, alignment):
    return (n + alignment - 1) & -alignment


def u32(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def xpr_image(icon, size):
    log2 = {64: 6, 128: 7}[size]
    icon = ImageOps.contain(icon, (size, size), Image.Resampling.LANCZOS)
    opaque = Image.new("RGBA", (size, size), "black")
    opaque.alpha_composite(icon, ((size - icon.width) // 2, (size - icon.height) // 2))
    dds = BytesIO()
    opaque.convert("RGB").save(dds, format="DDS", pixel_format="DXT1")
    data = dds.getvalue()
    pixel_bytes = size * size // 2
    if not (len(data) == 128 + pixel_bytes and data[:4] == b"DDS "
            and data[84:88] == b"DXT1"
            and struct.unpack_from("<II", data, 12) == (size, size)):
        raise ValueError("Pillow did not write a single-level DXT1 texture of the requested size.")
    # Xbox resource header: one Texture, byte offset zero, no mip chain.
    xpr_header = struct.pack("<4s8I", b"XPR0", 0x800 + pixel_bytes, 0x800,
                             0x00040001, 0, 0,
                             (log2 << 24) | (log2 << 20) | 0x00010C29,
                             0, 0xFFFFFFFF)
    return xpr_header.ljust(0x800, b"\xad") + data[128:]


def certificate_title(xbe, base, header_size):
    cert = u32(xbe, 0x118) - base
    if cert < 0x178 or cert + 0x5C > header_size or u32(xbe, cert) < 0x5C:
        raise ValueError("Invalid XBE certificate.")
    raw = xbe[cert + 12:cert + 92]
    title = raw.decode("utf-16-le").split("\0", 1)[0]
    if not title or not title.isascii() or not title.isprintable():
        raise ValueError("The existing XBE must have a printable ASCII title.")
    return title, u32(xbe, cert + 8)


def build(source, icon):
    if len(source) < 0x178 or source[:4] != b"XBEH":
        raise ValueError("Not an NXDK XBE.")
    base, header, image_size = struct.unpack_from("<III", source, 0x104)
    count, sections = struct.unpack_from("<II", source, 0x11C)
    sections -= base
    end = sections + count * SECTION.size
    if not (0 < count <= 1024 and 0x178 <= sections < end <= header <= len(source)):
        raise ValueError("XBE section table is outside the header.")
    records = [SECTION.unpack_from(source, sections + i * SECTION.size) for i in range(count)]
    first_raw = min((entry[3] for entry in records if entry[3] and entry[4]), default=0)
    for entry in records:
        if entry[4] and not (header <= entry[3] <= entry[3]+entry[4] <= len(source)):
            raise ValueError("XBE raw section range is invalid.")
        ptr = entry[5] - base
        if not 0 <= ptr < header:
            raise ValueError("XBE section name is outside the header.")
        name_end = source.find(b"\0", ptr, header)
        if name_end < 0:
            raise ValueError("XBE section name is not terminated.")
        if source[ptr:name_end] in TITLE_SECTIONS:
            raise ValueError("Input already has dashboard assets; start from the clean XBE.")
    title, title_id = certificate_title(source, base, header)
    resources = ((TITLE_SECTIONS[0], f"[default]\r\nTitleName={title}\r\n".encode("ascii")),
                 (TITLE_SECTIONS[1], xpr_image(icon, 128)),
                 (TITLE_SECTIONS[2], xpr_image(icon, 64)))
    new_table = aligned(header, 16)
    new_count = count + len(resources)
    names = new_table + new_count * SECTION.size
    refs = aligned(names + sum(len(name) + 1 for name, _ in resources), 2)
    new_header = aligned(refs + 2 * (1 + len(resources)), 4)
    if new_header > first_raw or any(source[header:new_header]):
        raise ValueError("Not enough unused XBE header space; clean input was not modified.")

    out = bytearray(source)
    out[new_table:new_table + count * SECTION.size] = source[sections:end]
    raw = aligned(len(out), 0x1000)
    virtual = base + aligned(image_size, 0x1000)
    out.extend(b"\0" * (raw - len(out)))
    for i, (name, data) in enumerate(resources):
        out[names:names + len(name) + 1] = name + b"\0"
        SECTION.pack_into(out, new_table + (count + i) * SECTION.size,
                          0x38, virtual, len(data), raw, len(data), base + names, 0,
                          base + refs + i * 2, base + refs + (i + 1) * 2,
                          hashlib.sha1(data).digest())
        out.extend(data)
        names += len(name) + 1
        raw = aligned(len(out), 0x1000)
        virtual += aligned(len(data), 0x1000)
        out.extend(b"\0" * (raw - len(out)))
    struct.pack_into("<II", out, 0x108, new_header, virtual - base)
    struct.pack_into("<II", out, 0x11C, new_count, base + new_table)
    return bytes(out), title, title_id


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--xbe", required=True, type=Path, help="Clean linked executable")
    cli.add_argument("--icon", required=True, type=Path, help="Local artwork file")
    cli.add_argument("--out", required=True, type=Path, help="New packaged XBE")
    args = cli.parse_args()
    if args.xbe.resolve() == args.out.resolve():
        cli.error("--out must differ from the clean input XBE")
    with Image.open(args.icon) as im:
        out, title, title_id = build(args.xbe.read_bytes(), im.convert("RGBA"))
    args.out.parent.mkdir(parents=True, exist_ok=True)
    from tempfile import NamedTemporaryFile
    with NamedTemporaryFile(dir=args.out.parent, delete=False) as file:
        temp = Path(file.name)
        file.write(out)
    try:
        temp.replace(args.out)
    finally:
        temp.unlink(missing_ok=True)
    print(f"Packaged dashboard icon: {args.out} ({title}, title ID {title_id:08X})")


if __name__ == "__main__":
    main()
