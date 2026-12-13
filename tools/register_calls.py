"""
Name:        register_calls.py
Description: where the 68000 program's calls through a register that the static analysis cannot follow go, from
             symbols.txt's tables and the data the assets name
Version:     0.2.0
Created:     29-11-2026
Modified:    12-12-2026
Author:      Sebastian Toyos

The analysis follows a register to a table only when it loads the table's address itself; these calls take a
handler from a record whose address the code keeps in memory (an object's field, a step list, a stream).
game_profile.REGISTER_CALLS says, for each call, where its handlers are; resolve() gives the addresses, and
add_to_analysis() hands them to the core's analysis: every tool that runs the decompiler calls it first
(tools/decompile.py, tools/check_structure.py).
Usage: python tools/register_calls.py [rom folder] prints each call and its targets.
"""

import re
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

import game_profile


def parse_symbols():
    """Read symbols.txt and return two dicts: data tables and all names."""
    symbols_path = game_profile.ROOT / "symbols.txt"
    data_tables = {}
    all_names = {}
    with open(symbols_path, "r") as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith("#"):
                continue
            parts = line.split()
            if len(parts) < 3:
                continue
            try:
                address = int(parts[0], 16)
            except ValueError:
                continue    # (func, param, comment... lines: no address first)
            kind = parts[1]
            name = parts[2]
            all_names[name] = address
            # Look for layout tokens in the rest of the line
            record = None
            count = None
            for token in parts[3:]:
                if token.startswith("record="):
                    record = int(token.split("=")[1])
                elif token.startswith("count="):
                    count = int(token.split("=")[1])
            if record is not None and count is not None:
                data_tables[name] = (address, record, count)
    return data_tables, all_names


def resolve_name(name, all_names):
    """Resolve a name to an address using symbols.txt or embedded hex."""
    if name in all_names:
        return all_names[name]
    # Check for hex digits after the last underscore
    if "_" in name:
        suffix = name.rsplit("_", 1)[1]
        if re.fullmatch(r"[0-9a-fA-F]+", suffix):
            return int(suffix, 16)
    raise SystemExit(f"Cannot resolve name: {name}")


def read_table_targets(image, table_name, offset, data_tables, all_names):
    """Read 32-bit big-endian longs from a table in the ROM image."""
    if table_name not in data_tables:
        raise SystemExit(f"Table {table_name} not found in symbols.txt with record= and count=")
    address, record, count = data_tables[table_name]
    targets = set()
    for i in range(count):
        pos = address + i * record + offset
        # Read 4 bytes big-endian
        b0 = image[pos]
        b1 = image[pos + 1]
        b2 = image[pos + 2]
        b3 = image[pos + 3]
        value = (b0 << 24) | (b1 << 16) | (b2 << 8) | b3
        masked = value & 0xFFFFFF
        if masked != 0:
            targets.add(masked)
    return targets


def scan_assets_refs(kind, field):
    """Scan assets/data/*.txt for refs of a specific kind and field."""
    targets = set()
    assets_dir = game_profile.ROOT / "assets" / "data"
    if not assets_dir.exists():
        return targets
    for f in assets_dir.glob("*.txt"):
        with open(f, "r") as fh:
            current_kind = None
            for line in fh:
                stripped = line.strip()
                # Check for header line: [NAME]  # KIND
                header_match = re.match(r"^\[.*\]\s+#\s+(.+)$", stripped)
                if header_match:
                    current_kind = header_match.group(1)
                    continue
                if current_kind == kind:
                    # Lines starting with FIELD + " ref "
                    if stripped.startswith(field + " ref "):
                        parts = stripped.split()
                        # The word after "ref" is the target name
                        if len(parts) >= 3 and parts[1] == "ref":
                            target_name = parts[2]
                            targets.add(target_name)
    return targets


def scan_assets_names(prefix):
    """Scan assets/data/*.txt for words after 'ref ' starting with prefix."""
    targets = set()
    assets_dir = game_profile.ROOT / "assets" / "data"
    if not assets_dir.exists():
        return targets
    for f in assets_dir.glob("*.txt"):
        with open(f, "r") as fh:
            for line in fh:
                stripped = line.strip()
                if "ref " in stripped:
                    # Find all occurrences of "ref " and check the following word
                    parts = stripped.split()
                    for i, part in enumerate(parts):
                        if part == "ref" and i + 1 < len(parts):
                            next_word = parts[i + 1]
                            if next_word.startswith(prefix):
                                targets.add(next_word)
    return targets


def resolve(image):
    """Resolve all register calls to their target addresses."""
    data_tables, all_names = parse_symbols()
    results = {}
    for call_address, sources in game_profile.REGISTER_CALLS.items():
        targets = set()
        for source in sources:
            kind = source[0]
            if kind == "table":
                _, name, offset = source
                table_targets = read_table_targets(image, name, offset, data_tables, all_names)
                targets.update(table_targets)
            elif kind == "refs":
                _, ref_kind, field = source
                target_names = scan_assets_refs(ref_kind, field)
                for name in target_names:
                    addr = resolve_name(name, all_names)
                    targets.add(addr)
            elif kind == "names":
                _, prefix = source
                target_names = scan_assets_names(prefix)
                for name in target_names:
                    addr = resolve_name(name, all_names)
                    targets.add(addr)
        results[call_address] = sorted(targets)
    return results


def add_to_analysis():
    """From here on the analysis's targets of a call through a register have resolve()'s beside them, for the calls the
    profile gives"""
    from m68000 import function

    analysis_targets = function.Found.targets
    resolved = None

    def targets(self, address):
        nonlocal resolved
        found = analysis_targets(self, address)
        if address not in game_profile.REGISTER_CALLS:
            return found
        if resolved is None:    # (set whole: the decompiler's threads come here at once)
            resolved = resolve(self.image)
        missing = [target for target in resolved[address] if target not in self.instructions]
        if missing:
            raise SystemExit(f"register_calls.py: {address:06X} goes to " + " ".join(f"{t:06X}" for t in missing)
                             + ", where the analysis finds no instruction")
        return sorted(set(found) | set(resolved[address]))

    function.Found.targets = targets


def main(arguments):
    source = Path(arguments[0]) if arguments else game_profile.ROOT / "rom"
    image = game_profile.rom.build_program(game_profile.rom.load_set(source))
    results = resolve(image)
    for call_address in sorted(results.keys()):
        targets = results[call_address]
        print(f"{call_address:06X}: {len(targets)} targets: " + " ".join(f"{t:06X}" for t in targets))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))