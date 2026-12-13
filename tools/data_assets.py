"""
Name:        data_assets.py
Description: Sunset Riders' 68000 program's data as text by name, a file a theme, and back byte for byte
Version:     0.5.1
Created:     27-11-2026
Modified:    07-12-2026
Author:      Sebastian Toyos

Usage: python tools/data_assets.py [rom folder or .zip] [--out FOLDER] [--check]
Writes assets/data (tools/core/data_text.py says the format: the 68000's, big endian, 32-bit refs): a FAMILY.txt a
theme (areas, pictures, poses, animations, players, palettes, objects, spawns, texts, rank, demos, system, tables,
handlers, fill, code_read) and layout.txt (where each piece is). --check gives the pieces back from them and compares
them with the ROM set's program (064eac02.8e and 064eac03.8g, 064eab04.10e and 064eab05.10g: tools/ssriders_rom.py):
every byte that is not code, the bytes of code the program reads as data, and no other byte of code.

Every byte of the program that is not code is in a piece: what tools/data_walk.py walks (a span a piece, of its
kind), the tables the analysis describes (the vectors, the tables of code addresses, symbols.txt's records, the
tables whose length the code bounds), the data the code points at, and the fill. The bytes of code the program reads
as data (the walk's code_reads) are pieces too, over the code they are, a kind by what reads them, in a family of
their own, code_read, with those bytes and no more: the game has no code to read. No piece names an address in them,
and no number of the C takes their names (the profile's PIECE_GROUPS_UNNAMED). The analysis takes minutes, so
what the pieces are cut from is kept in build/cache/data_assets_program.json, and made again when the ROM set,
symbols.txt or a source the analysis and the walk run on changes.

A piece's name is symbols.txt's for its address, or the one the named piece that holds its address gives it
(derive_names: a table's entry NAME_N, a record's field NAME_FIELD, a stream's command NAME_COMMAND_N, a step list's
steps NAME_step_N), or else its kind and where it is (KIND_XXXXXX); extracting counts the pieces with a name.
A ref to a place in the code takes the code's name with its address at the end, as the runtime finds it
(runtime/src/assets.c, code_address): symbols.txt's name where it ends in one (frame_command_set_animation_flags), else that name
and _xxxxxx (a function symbols.txt names draw_score is draw_score_00a2c4 in the assets), func_XXXXXX for a function
it does not name, loc_XXXXXX for another instruction.

A piece is written in its kind's format: the streams and lists tools/data_shapes.py has a grammar for a command a
line ("call_frame u8 0x00 0x20 ref frame_command_set_animation_flags u16 0x0040 u8 0x03 0x02"), the texts a segment a line, its
characters as text "..." (CHARACTERS), the palettes as rgb colours (the K053251's xBGR_555 words, 0xRRGGBB), the
kinds LAYOUTS gives as words, longs, pointers or records a field a line, the tile maps as their cells a row a line
(packed again by the game's packer's rule on reading: data_shapes.PACKERS), the areas' maps and map chunks as rows
along the scroll (put back in their chunks on reading), their chunk lists a row of chunks a line, the metatiles and the pictures' tiles 16 words a line, the
fonts a character a line, the poses' arrays as bytes, words or longs by their slot (piece_forms), and the rest as
bytes, a ref wherever the
analysis says an address is. A piece of a kind with a grammar whose bytes do not follow it is written as bytes, and
extracting says how many.
"""
import hashlib
import json
import re
import sys
from bisect import bisect_left, bisect_right
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)
import data_text  # noqa: E402  (the core's: the pieces as text and back)
import data_shapes  # noqa: E402  (the game's: the streams' commands, a line each)
from data_walk import AREA_LAYERS, AREA_TABLE, FONT_COUNT, FONTS, POSE_ENTRY  # noqa: E402

ROOT = game_profile.ROOT
OUT = ROOT / "assets" / "data"
CACHE = ROOT / "build" / "cache" / "data_assets_program.json"
# what the cache is made from, besides the program's bytes
SOURCES = sorted((TOOLS / "core" / "m68000").glob("*.py")) + [
    TOOLS / "core" / "coverage.py", TOOLS / "core" / "disassemble.py", TOOLS / "data_walk.py",
    TOOLS / "ssriders_rom.py", TOOLS / "game_profile.py", ROOT / "symbols.txt"]
CACHE_VERSION = 4           # what analyse() gives: one more when it changes
# a code name the runtime finds the address of: _ and six hex digits at its end (runtime/src/assets.c)
ENDS_IN_ADDRESS = re.compile(r"_[0-9A-Fa-f]{6}$")
CODE_READ = "code_read"     # the family of the bytes of code the program reads as data
# the walk's kinds by theme: a file a family
FAMILY_KINDS = {
    "areas": ("metatiles", "tile map", "map", "map chunks", "metatile attributes", "chunk list", "unused metatile data",
              "area record", "area table", "area animated tiles", "area bytes", "area words", "scroll steps",
              "scroll list"),
    "pictures": ("tiles", "picture indexes", "picture header", "picture script", "unused picture data", "font",
                 "font table", "word map", "attribute words"),
    "poses": ("pose", "pose array", "pose table", "unused pose data", "part records", "part sprites", "sprite list",
              "sprite list table", "sprite stream", "sprite stream table", "unused sprite data", "object frames",
              "object link", "base records"),
    "animations": ("animation stream", "animation", "animation table", "animation pairs", "animation bases",
                   "sequence"),
    "players": ("player animation", "player animation table", "player script", "player script table",
                "player offsets", "player offset table", "player records", "player sounds"),
    "palettes": ("palettes", "palette list", "palette record", "palette table", "palette steps", "palette step bits",
                 "palette banks", "colour cycle", "colour cycles", "fade", "unused palette data"),
    "objects": ("object script", "object list", "object slots", "object type bytes", "child script",
                "child script table", "step", "step list", "step list table", "unused step", "box", "offset pairs",
                "unused offset pairs", "direction vectors", "direction offsets", "direction steps", "angle table",
                "scale table", "scale steps", "scale step table", "unused scale steps"),
    "spawns": ("spawn list", "spawn script", "spawn script table", "spawn list table", "spawn list shifts",
               "timed spawn"),
    "texts": ("text", "text table", "unused text data", "default score", "score table"),
    "rank": ("rank pairs", "rank words", "rank bytes", "rank steps", "rank step table", "rank bases",
             "unused rank data", "difficulty words"),
    "demos": ("demo", "demo inputs", "demo inputs table", "unused demo inputs", "demo table"),
    "system": ("checksum", "checksum areas", "RAM test bits", "test values", "unused test data", "start values",
               "RAM addresses", "bit masks", "queued words"),
}
# the analysis's tables and the rest, by theme
TABLE_FAMILIES = {"vectors": "handlers", "records": "handlers", "code table": "handlers", "bounded table": "tables",
                  "data": "tables", "fill": "fill"}
# how a kind's bytes are laid out (tools/data_walk.py's comments and the code they cite): words, longs (numbers),
# pointers (addresses), or records of 'size' bytes, a field a line ((offset, name, type): u8, s8, u16, s16, u32 or
# ref), after a 'head' of fields and before an 'end' mark of that many bytes; a kind of pieces of more than one
# structure has 'variants', each piece in the first it fits; a kind not here is bytes
LAYOUTS = {
    "animation bases": {"unit": "pointers"},
    "animation pairs": {"unit": "words"},
    "animation table": {"unit": "pointers"},
    # the scroll's progress it is due at (05CB9C against $106032 or $106036), its x and y, which 05CBDC moves by how far
    # the scroll has gone past it, and the offset of its batch in 068996's
    "area animated tiles": {"unit": "records", "size": 8, "end": 2, "fields": [(0, 'progress', 'u16'), (2, 'x', 'u16'), (4, 'y', 'u16'), (6, 'batch_offset', 'u16')]},
    "area record": {"unit": "records", "size": 114, "fields": [(0, 'flags', 'u8'), (1, 'width_0', 'u8'), (2, 'length_0', 'u16'), (4, 'length_1', 'u16'), (6, 'width_1', 'u8'), (10, 'scroll_steps_0', 'ref'), (14, 'scroll_steps_1', 'ref'), (18, 'metatiles_0', 'ref'), (22, 'metatiles_1', 'ref'), (26, 'map_0', 'ref'), (30, 'map_1', 'ref'), (34, 'data_end_0', 'u32'), (38, 'data_end_1', 'u32'), (42, 'read_end_0', 'u32'), (46, 'read_end_1', 'u32'), (90, 'animated_tiles_0', 'ref'), (94, 'animated_tiles_1', 'ref'), (98, 'data_0', 'ref'), (102, 'data_1', 'ref'), (106, 'chunks_0', 'ref'), (110, 'chunks_1', 'ref')]},
    "area table": {"unit": "pointers"},
    "area words": {"unit": "words"},
    "attribute words": {"unit": "words"},
    "base records": {"variants": [{"unit": "pointers"}, {"unit": "records", "size": 10, "fields": [(0, 'word_0', 'u16'), (2, 'word_2', 'u16'), (4, 'word_4', 'u16'), (6, 'animations', 'ref')]}]},  # +6 to the object's +4C (007DE0)
    "bit masks": {"unit": "words"},
    "box": {"unit": "words"},
    "checksum": {"unit": "words"},
    "checksum areas": {"unit": "records", "size": 10, "fields": [(0, 'first_byte', 'u32'), (4, 'blocks', 'u16'), (6, 'checksum_address', 'ref')]},
    "child script table": {"unit": "pointers"},
    # an entry of the high scores at $104400 (00AC1C copies them): three initials and the text's end mark (00AC0A-00AC16
    # write a player's so), and the score (00A4CE "cmp.l ($4,A6), D7")
    "default score": {"unit": "records", "size": 8, "fields": [(0, 'initial_0', 'u8'), (1, 'initial_1', 'u8'), (2, 'initial_2', 'u8'), (3, 'initials_end', 'u8'), (4, 'score', 'u32')]},
    # the stage ($104300) and each player's lives ($104200 + 0x40 a player), 00316E-0031DA
    "demo": {"unit": "records", "size": 10, "fields": [(0, 'stage', 'u8'), (1, 'byte_1', 'u8'), (2, 'player_1_lives', 'u8'), (3, 'player_2_lives', 'u8'), (4, 'player_3_lives', 'u8'), (5, 'player_4_lives', 'u8'), (6, 'byte_6', 'u8'), (7, 'byte_7', 'u8'), (8, 'byte_8', 'u8'), (9, 'byte_9', 'u8')]},
    "demo inputs": {"unit": "records", "size": 2, "fields": [(0, 'input', 'u8'), (1, 'frames', 'u8')]},
    "demo inputs table": {"unit": "pointers"},
    "demo table": {"unit": "pointers"},
    "difficulty words": {"unit": "words"},
    "direction offsets": {"unit": "words"},
    "direction steps": {"unit": "words"},
    "direction vectors": {"unit": "records", "size": 4, "fields": [(0, 'x', 's16'), (2, 'y', 's16')]},
    "font table": {"unit": "pointers"},
    "object frames": {"unit": "records", "size": 8, "fields": [(0, 'byte_0', 'u8'), (1, 'byte_1', 'u8'), (2, 'word_2', 'u16'), (4, 'word_4', 'u16'), (6, 'byte_6', 's8'), (7, 'byte_7', 's8')]},
    "object link": {"unit": "pointers"},
    # the objects less one (05BF08's dbra), then each object's two words to its +50 and +54 and its script (05BF18)
    "object list": {"unit": "records", "size": 8, "head": [(0, 'count_less_one', 'u16')], "fields": [(0, 'word_0', 'u16'), (2, 'word_2', 'u16'), (4, 'script', 'ref')]},
    "object slots": {"unit": "longs"},
    "offset pairs": {"unit": "words"},
    "palette list": {"unit": "pointers"},
    "palette step bits": {"unit": "words"},
    "palette steps": {"unit": "pointers"},
    "palette table": {"unit": "pointers"},
    "palettes": {"unit": "words"},
    # 013CE6 ORs the first word into the part's flags at +2
    "part records": {"unit": "records", "size": 8, "fields": [(0, 'flags', 'u16'), (2, 'word_2', 'u16'), (4, 'word_4', 'u16'), (6, 'word_6', 'u16')]},
    "part sprites": {"unit": "records", "size": 6, "head": [(0, 'head_byte_0', 'u8')], "fields": [(0, 'byte_0', 'u8'), (1, 'byte_1', 's8'), (2, 'byte_2', 's8'), (3, 'byte_3', 'u8'), (4, 'byte_4', 'u8'), (5, 'byte_5', 'u8')]},
    # where the tiles go (05A654 -> A4), the tiles (05A658 -> A5, 32 bytes each by an index byte), the columns (the
    # inner count, 05A65E) and the rows (05A660), the stride between rows (05A662) and the index bytes (05A664)
    "picture header": {"variants": [{"unit": "records", "size": 14, "fields": [(0, 'destination', 'u32'), (4, 'long_4', 'u32'), (8, 'tiles', 'ref'), (12, 'columns', 'u8'), (13, 'rows', 'u8')]}, {"unit": "records", "size": 20, "fields": [(0, 'destination', 'u32'), (4, 'long_4', 'u32'), (8, 'tiles', 'ref'), (12, 'columns', 'u8'), (13, 'rows', 'u8'), (14, 'stride', 's16'), (16, 'indexes', 'ref')]}]},
    "player animation": {"unit": "records", "size": 6, "head": [(0, 'head_word_0', 'u16')], "fields": [(0, 'byte_0', 'u8'), (1, 'byte_1', 'u8'), (2, 'word_2', 'u16'), (4, 'offset_x', 's8'), (5, 'offset_y', 's8')]},  # 055632, 055644: negated by the flips (+B bits 4, 5)
    "player animation table": {"unit": "pointers"},
    "player offset table": {"unit": "pointers"},
    "player offsets": {"unit": "records", "size": 6, "fields": [(0, 'word_0', 'u16'), (2, 'word_1', 'u16'), (4, 'byte_0', 'u8')]},
    # the player's block at $104200 + 0x40 a player (04F5DC), the type byte to the object's +20 (04F5E6), the
    # animations to its +4C and the scripts to its +A4 (04F87C, 04F880)
    "player records": {"variants": [{"unit": "pointers"}, {"unit": "records", "size": 30, "fields": [(0, 'player_ram', 'u32'), (4, 'word_4', 'u16'), (6, 'word_6', 'u16'), (8, 'object_type', 'u8'), (9, 'byte_9', 'u8'), (10, 'long_10', 'u32'), (14, 'long_14', 'u32'), (18, 'long_18', 'u32'), (22, 'animations', 'ref'), (26, 'scripts', 'ref')]}]},
    "player script table": {"unit": "pointers"},
    "player sounds": {"unit": "words"},
    "pose table": {"unit": "pointers"},
    "queued words": {"unit": "words"},
    "RAM addresses": {"unit": "longs"},
    "rank bases": {"unit": "words"},
    "rank pairs": {"unit": "words"},
    "rank step table": {"unit": "pointers"},
    "rank steps": {"unit": "words"},
    "rank words": {"unit": "words"},
    "scale step table": {"unit": "pointers"},
    "scale steps": {"unit": "words"},
    "scale table": {"unit": "words"},
    "score table": {"unit": "pointers"},
    "scroll list": {"unit": "longs"},
    "scroll steps": {"unit": "records", "size": 14, "end": 2, "fields": [(0, 'word_0', 'u16'), (2, 'long_2', 'u32'), (6, 'long_6', 'u32'), (10, 'byte_10', 'u8'), (11, 'byte_11', 'u8'), (12, 'byte_12', 'u8'), (13, 'byte_13', 'u8')]},
    "sequence": {"unit": "records", "size": 6, "end": 2, "fields": [(0, 'frames', 'u16'), (2, 'handler', 'ref')]},
    "spawn list": {"unit": "records", "size": 4, "end": 4, "fields": [(0, 'position', 'u16'), (2, 'type', 'u16')]},
    "spawn list table": {"unit": "pointers"},
    "spawn script table": {"unit": "pointers"},
    "sprite list": {"unit": "records", "size": 14, "head": [(0, 'count', 'u16')], "fields": [(0, 'flags', 'u8'), (2, 'word_0', 'u16'), (4, 'word_1', 'u16'), (6, 'word_2', 'u16'), (8, 'word_3', 'u16'), (10, 'word_4', 'u16'), (12, 'word_5', 'u16')]},
    "sprite list table": {"unit": "pointers"},
    "sprite stream table": {"variants": [{"unit": "pointers"}, {"unit": "records", "size": 6, "fields": [(0, 'word_0', 'u16'), (2, 'ref_2', 'ref')]}]},
    "step list table": {"unit": "pointers"},
    "text table": {"unit": "pointers"},
    "timed spawn": {"unit": "records", "size": 10, "fields": [(0, 'x', 'u16'), (2, 'y', 'u16'), (4, 'byte_0', 'u8'), (5, 'step', 'u8')]},
    "unused demo inputs": {"unit": "records", "size": 2, "fields": [(0, 'input', 'u8'), (1, 'frames', 'u8')]},
    "unused offset pairs": {"unit": "words"},
    "unused palette data": {"unit": "words"},
}
# the texts' characters: ASCII, @ the blank (and none for ", \ and #: \xNN in a text)
CHARACTERS = {byte: chr(byte) for byte in range(0x21, 0x7F) if chr(byte) not in '"\\#@'}
CHARACTERS[0x40] = " "
# the colours: the K053251's palette RAM words (MAME's xBGR_555)
M68000 = data_text.Format("big", 4, 6, "the program", "tools/core/data_text.py", colour="xBGR_555",
                          characters=CHARACTERS)
PALETTE = 32                # a palette's bytes: 16 colours
VECTORS = 0x400


def runs(classes, wanted):
    """The runs [(first, stop)] of the bytes of class 'wanted', in order"""
    found = []
    for address in sorted(address for address, kind in classes.items() if kind == wanted):
        if found and found[-1][1] == address:
            found[-1][1] = address + 1
        else:
            found.append([address, address + 1])
    return [tuple(run) for run in found]


def analyse(image):
    """What the pieces are cut from, from the analysis and the walk (see program())"""
    import coverage           # (the core's: the analysis by the profile, and the classes of the bytes)
    import data_walk          # (the game's: the data the engines read)
    analysis = coverage.disassemble.Analysis(image, coverage.disassemble.load_symbols(ROOT / "symbols.txt"), set())
    analysis.run()
    walk = data_walk.Walk(analysis)
    walk.run()
    analysis.described.extend((first, stop) for first, (stop, _) in walk.spans.items())
    references = coverage.data_references(analysis)
    classes = coverage.classify(analysis, references)
    symbols = analysis.symbols
    tables = [(0, VECTORS, "vectors", "vectors")]
    for address, symbol in sorted(symbols.items()):
        if symbol.kind == "data" and symbol.layout is not None:
            tables.append((address, address + symbol.layout.record * symbol.layout.count, "records", symbol.name))
    tables += [(table, stop, "code table", None) for table, stop in sorted(analysis.table_ends.items())]
    tables += [(table, table + stride * (entries - 1) + size, "bounded table", None)
               for table, (entries, stride, size, _, _, _) in sorted(analysis.bounded_tables.items())]
    code_names = {}
    for address in analysis.instructions:
        symbol = symbols.get(address)
        if symbol is not None and symbol.kind in ("func", "code"):
            code_names[address] = symbol.name if ENDS_IN_ADDRESS.search(symbol.name) else f"{symbol.name}_{address:06x}"
        elif address in analysis.functions:
            code_names[address] = f"func_{address:06X}"
        else:
            code_names[address] = f"loc_{address:06X}"
    return {
        "code": runs(classes, coverage.CODE),
        "spans": sorted((first, stop, kind) for first, (stop, kind) in walk.spans.items()),
        "code_reads": sorted((first, stop, kind) for first, (stop, kind, _) in walk.code_reads.items()),
        "tables": tables,
        "referenced": runs(classes, coverage.DATA),
        "fill": runs(classes, coverage.FILL),
        "starts": sorted(references),
        "pointers": sorted(set(analysis.data_words) | set(analysis.data_fields)),
        "code_names": sorted(code_names.items()),
        "data_names": sorted((address, symbol.name) for address, symbol in symbols.items() if symbol.kind == "data"),
        "texts": sorted((start, sorted(forms)) for start, forms in walk.text_forms.items()),
    }


def program(image):
    """What the pieces are cut from: {code, referenced, fill: [(first, stop)] runs of those classes; spans: the walk's
    [(first, stop, kind)]; code_reads: the walk's [(first, stop, kind)] of the code the program reads as data;
    tables: the analysis's [(first, stop, kind, name or None)] (vectors, records, code table, bounded table);
    starts: the places the code or symbols.txt points at; pointers: the places of the 32-bit code and data
    addresses the tables hold; code_names: {address: name} of every instruction (symbols.txt's, func_XXXXXX for a
    function, loc_XXXXXX); data_names: {address: name} of symbols.txt's data; texts: {start: [the forms its
    first segment is read with]}}; from the cache when it is the same program and sources"""
    digest = hashlib.sha1(bytes(image) + bytes([CACHE_VERSION]))
    for source in SOURCES:
        digest.update(source.read_bytes())
    key = digest.hexdigest()
    found = None
    if CACHE.exists():
        try:
            found = json.loads(CACHE.read_text(encoding="ascii"))
        except (OSError, ValueError):
            found = None
    if found is None or found.get("key") != key:
        print("analysing the program (its code, the walk's data): a few minutes; kept in", CACHE)
        found = analyse(image)
        found["key"] = key
        CACHE.parent.mkdir(parents=True, exist_ok=True)
        CACHE.write_text(json.dumps(found), encoding="ascii")
    found["code_names"] = {address: name for address, name in found["code_names"]}
    found["data_names"] = {address: name for address, name in found["data_names"]}
    found["texts"] = {start: forms for start, forms in found["texts"]}
    for key in ("code", "referenced", "fill"):
        found[key] = [tuple(run) for run in found[key]]
    for key in ("spans", "code_reads"):
        found[key] = [tuple(span) for span in found[key]]
    found["tables"] = [tuple(table) for table in found["tables"]]
    return found


FAMILY_OF = {kind: family for family, kinds in FAMILY_KINDS.items() for kind in kinds}


def slug(kind):
    """'RAM addresses' -> 'ram_addresses'"""
    return re.sub(r"[^0-9a-z]+", "_", kind.lower()).strip("_")


def pieces(found, size):
    """[(first, stop, kind, name, family)] of every byte of 0..size that is not code, in order: the walk's spans, then
    the analysis's tables, the data the code points at and the fill, each cut to the bytes nothing before holds; and
    the bytes of code the program reads as data, by what reads them"""
    taken = bytearray(size)
    for first, stop in found["code"]:
        taken[first:stop] = bytes([1]) * (stop - first)
    code = bytes(taken)
    out = []
    names = set()

    def take(first, stop, kind, name, family):
        if name in names:
            raise SystemExit(f"{name}: two pieces")
        names.add(name)
        taken[first:stop] = bytes([1]) * (stop - first)
        out.append((first, stop, kind, name, family))

    def free(first, stop, cuts=()):
        """The runs of first..stop no piece and no code holds, cut at 'cuts' too"""
        found_runs = []
        for address in range(first, stop):
            if taken[address]:
                continue
            if found_runs and found_runs[-1][1] == address and address not in cuts:
                found_runs[-1][1] = address + 1
            else:
                found_runs.append([address, address + 1])
        return found_runs

    data_names = found["data_names"]
    for first, stop, kind in found["spans"]:
        take(first, stop, kind, data_names.get(first) or f"{slug(kind)}_{first:06x}", FAMILY_OF[kind])
    for first, stop, kind, name in found["tables"]:
        base = name or data_names.get(first) or f"{slug(kind)}_{first:06x}"
        for run_first, run_stop in free(first, stop):
            take(run_first, run_stop, kind, base if run_first == first else f"{base}_{run_first:06x}",
                 TABLE_FAMILIES[kind])
    cuts = set(found["starts"]) | set(data_names)
    for first, stop in found["referenced"]:
        for run_first, run_stop in free(first, stop, cuts):
            take(run_first, run_stop, "data", data_names.get(run_first) or f"data_{run_first:06x}", "tables")
    for first, stop in found["fill"]:
        for run_first, run_stop in free(first, stop):
            take(run_first, run_stop, "fill", f"fill_{run_first:06x}", "fill")
    for first, stop in free(0, size):
        raise SystemExit(f"{first:06X}-{stop - 1:06X}: not code, and no piece holds it")
    end = 0
    for first, stop, kind in found["code_reads"]:
        if first < end or not all(code[first:stop]):
            raise SystemExit(f"{first:06X}-{stop - 1:06X}: a {kind}, and not code of its own")
        end = stop
        take(first, stop, kind, f"{slug(kind)}_{first:06x}", CODE_READ)
    return sorted(out)


def piece_forms(image, all_pieces):
    """{first: form} of the pieces whose format needs more than their bytes: an area's map and map chunks (its entries'
    size, 2 when its layer's flag says words (04EF0A), and the entries across: its width in chunks times 8, or 8),
    a chunk list (its width: a row of chunks a line, 04F3E8),
    a font (a character's bytes: 4 for font 0, 8 for font 1) and a pose array (the most bytes an entry has of the
    slots the poses that name it put it in: POSE_ENTRY)"""
    kinds = {first: kind for first, _, kind, _, _ in all_pieces}

    def long(at):
        return int.from_bytes(image[at:at + 4], "big")

    forms = {}
    records, at = [], AREA_TABLE
    while not records or at < min(records):
        records.append(long(at))
        at += 4
    for record in records:
        for shift, width, _, _, _, _, _, data, chunk_list in AREA_LAYERS:
            size = 2 if (image[record] >> shift) & 2 else 1
            kind = kinds.get(long(record + data))
            if kind in ("map", "map chunks"):
                forms[long(record + data)] = (size, 8 * image[record + width] if kind == "map" else 8)
            if kinds.get(long(record + chunk_list)) == "chunk list":
                forms[long(record + chunk_list)] = image[record + width]
    for number in range(FONT_COUNT):
        forms[long(FONTS + 4 * number)] = 4 << number
    for first, stop, kind, _, _ in all_pieces:
        if kind != "pose":
            continue
        try:
            commands = data_shapes.SHAPES["pose"](image[first:stop], None)
        except data_shapes.NotThis:
            continue
        at, slot = first, 0
        for label, types in commands:
            if label == "count":
                slot = 0
            elif label == "array":
                if kinds.get(long(at)) == "pose array":
                    forms[long(at)] = max(forms.get(long(at), 1), POSE_ENTRY[slot])
                slot += 1
            at += sum(data_shapes.size_of(type_name) for type_name in types)
    return forms


def piece_lines(first, stop, kind, image, sorted_pointers, names, follows=None, forms=(), form=None):
    """A piece's lines, by its kind (and its layout), and whether they are its format's (False: a kind with a format
    whose bytes do not follow it, written as plain_lines); sorted_pointers: the places a 32-bit address starts,
    follows: (kind, length) of the piece that ends where it starts, forms: a text's first segment's forms, form: what
    piece_forms says of it"""
    data = image[first:stop]
    if kind in ("map", "map chunks", "font"):
        try:
            if form is None:
                raise data_shapes.NotThis(0, "no form")
            if kind == "font":
                lines = data_shapes.lines(M68000, data, data_shapes.font(data, form), names)
            else:
                lines = data_shapes.map_lines(M68000, data, *form)
            if lines is not None:
                return lines, True
        except data_shapes.NotThis:
            pass
        return plain_lines(first, stop, kind, image, sorted_pointers, names), False
    if kind == "chunk list" and form and len(data) % form == 0:
        return [f"row u8 " + " ".join(f"0x{byte:02X}" for byte in data[at:at + form])
                for at in range(0, len(data), form)], True
    if kind == "pose array":
        unit = {1: "bytes", 2: "words", 4: "longs"}[form or 1]
        return plain_lines(first, stop, kind, image, sorted_pointers, names, unit), True
    if kind == "tile map":
        try:
            return data_shapes.tile_map_lines(M68000, data), True
        except data_shapes.NotThis:
            return plain_lines(first, stop, kind, image, sorted_pointers, names), False
    if kind in data_shapes.SHAPES or kind == "text":
        try:
            if kind == "text":
                if len(forms) != 1:
                    raise data_shapes.NotThis(0, f"read with {len(forms)} forms")
                commands = data_shapes.text(data, forms[0])
            else:
                commands = data_shapes.SHAPES[kind](data, follows)
            lines = data_shapes.lines(M68000, data, commands, names)
        except data_shapes.NotThis:
            lines = None
        if lines is not None:
            return lines, True
        return plain_lines(first, stop, kind, image, sorted_pointers, names), False
    if kind == "palettes" or kind == "unused palette data" and len(data) % PALETTE == 0:
        return M68000.colour_lines(data), True
    return plain_lines(first, stop, kind, image, sorted_pointers, names), True


def record_lines(data, layout, names):
    """A piece's lines as the records 'layout' says, or None if its length is not theirs"""
    rec_size = layout["size"]
    fields = layout["fields"]
    head_fields = layout.get("head", [])
    end = layout.get("end", 0)
    head_stop = 0
    for offset, _, field_kind in head_fields:
        field_size = M68000.ref_bytes if field_kind == "ref" else data_text.TYPES[field_kind][0]
        head_stop = max(head_stop, offset + field_size)
    if head_stop + end > len(data) or (len(data) - head_stop - end) % rec_size:
        return None
    lines = M68000.record_lines(data[:head_stop], head_fields, names) if head_fields else []
    count = (len(data) - head_stop - end) // rec_size
    for index in range(count):
        lines.append(f"# {index}")
        lines += M68000.record_lines(
            data[head_stop + index * rec_size:head_stop + (index + 1) * rec_size], fields, names)
    tail = data[head_stop + count * rec_size:]
    if end:
        lines += M68000.word_lines(tail) if len(tail) % 2 == 0 else M68000.byte_lines(tail)
    return lines


def plain_lines(first, stop, kind, image, sorted_pointers, names, unit=None):
    """A piece's lines by its layout (words, longs, pointers or records; of a kind with variants, the first its bytes
    fit: pointers whose every long that is not 0 is an address, records of its length) or as bytes, a ref where an
    address starts; 'unit': the piece's own (words, longs or bytes) over its kind's"""
    data = image[first:stop]
    layout = LAYOUTS.get(kind, {})
    if kind == "fill":
        return M68000.run_lines(data)
    if "variants" in layout:
        for variant in layout["variants"]:
            if variant["unit"] == "pointers" and len(data) % 4 == 0 and all(
                    not value or names.name(value) for value in
                    (int.from_bytes(data[at:at + 4], "big") for at in range(0, len(data), 4))):
                return M68000.long_lines(data, names)
            if variant["unit"] == "records":
                lines = record_lines(data, variant, names)
                if lines is not None:
                    return lines
            if variant["unit"] in ("words", "longs") and len(data) % (2 if variant["unit"] == "words" else 4) == 0:
                unit = unit or variant["unit"]
                break
    unit = unit or layout.get("unit")
    if unit == "pointers" or kind in ("vectors", "code table"):
        if len(data) % 4 == 0:
            return M68000.long_lines(data, names)
    if unit == "records":
        lines = record_lines(data, layout, names)
        if lines is not None:
            return lines
    lines = []
    at = 0
    for pointer in sorted_pointers[bisect_left(sorted_pointers, first):bisect_right(sorted_pointers, stop - 4)]:
        offset = pointer - first
        if offset < at:
            continue
        lines += unit_lines(data[at:offset], at, unit)
        value = int.from_bytes(data[offset:offset + 4], M68000.order)
        target = names.name(value)
        lines.append(f"ref {target}" if target else f"u32 0x{value:08X}")
        at = offset + 4
    return lines + unit_lines(data[at:], at, unit)


def unit_lines(chunk, offset, unit):
    """A run of a piece between its addresses, 'offset' bytes into it: words or longs when the kind is and the run
    lies on them, else bytes"""
    if unit == "words" and len(chunk) % 2 == 0 and offset % 2 == 0:
        return M68000.word_lines(chunk)
    if unit == "longs" and len(chunk) % 4 == 0 and offset % 4 == 0:
        return M68000.long_lines(chunk)
    return M68000.byte_lines(chunk)


def by_place(name):
    """Whether a piece's name only says where it is (KIND_XXXXXX, or a table's NAME_XXXXXX past its start)"""
    return re.search(r"_[0-9a-f]{6}$", name) is not None


def held(lines, kind=None):
    """[(role, target)] of the pieces a piece's lines name at their start ('ref NAME', not NAME+0xN), in order; the
    role is the line's label (a record's field, a command), after the record's number when the piece has more than
    one and with its count among the piece's refs when the label comes back, or the 4-byte entry the ref is at; a
    step list's steps are its base's NAME+0xN, role step_N; an animation table's entries are its pose table, poses,
    then its animations from 0"""
    records = sum(1 for line in lines if re.fullmatch(r"# \d+", line))
    found, at, record, base = [], 0, None, None
    for line in lines:
        tokens = line.split()
        if tokens[:2] == ["base", "ref"] and len(tokens) == 3:
            base = tokens[2]
        if tokens[:2] == ["offsets", "u16"] and base and "+" not in base:
            # a step list: the steps are at its base plus each offset, up to FFFF (013016)
            for value in tokens[2:]:
                if value != "0xFFFF":
                    found.append(["step", None, None, f"{base}+{value}"])
            continue
        if line.startswith("#"):
            number = re.fullmatch(r"# (\d+)", line)
            if number:
                record = number.group(1)
            continue
        label = tokens.pop(0) if tokens and tokens[0] not in data_shapes.SIZES else None
        type_name = None
        for token in tokens:
            if token in data_shapes.SIZES:
                type_name = token
                continue
            if type_name is None:           # not typed values (a text, colours, a row): no more places
                at = None
                break
            if type_name == "ref" and "+" not in token:
                found.append([label, record if records > 1 else None, at, token])
            if at is not None:
                at += data_shapes.SIZES[type_name]
    labels = {}
    for ref in found:
        labels[ref[0]] = labels.get(ref[0], 0) + 1
    counts, out = {}, []
    for ordinal, (label, record, at, target) in enumerate(found):
        if label is None and kind == "animation table" and at is not None and at % 4 == 0:
            # the pose table, then the animations from 0 (the object's +4C points past the pose table: 013038)
            role = "poses" if at == 0 else str(at // 4 - 1)
        elif label is None:
            role = str(at // 4) if at is not None and at % 4 == 0 else str(ordinal)
        elif labels[label] > 1 and record is None:
            role = f"{label}_{counts.get(label, 0)}"
            counts[label] = counts.get(label, 0) + 1
        else:
            role = label
        out.append((role if record is None else f"{record}_{role}", target))
    return out


def derive_names(all_pieces, lines_of, taken, fixed):
    """The pieces' names, the ones that only say where a piece is given by the named piece that holds its address:
    an entry of a table, 'player_records_2', a record's field, 'area_records_3_map_0', a stream's command,
    'billy_animations_4_stream_1'. A generation at a time (a piece takes its name from the pieces named before), the
    first holder in the program's order; 'taken' are the names in use besides the pieces' (the functions'), 'fixed'
    the pieces symbols.txt names, which keep theirs"""
    names = {first: name for first, _, _, name, _ in all_pieces}
    first_of = {name: first for first, name in names.items()}

    def place(target):
        """The address 'NAME' or 'NAME+0xN' names, when a piece starts there"""
        base, _, offset = target.partition("+")
        if base not in first_of:
            return None
        address = first_of[base] + (int(offset, 16) if offset else 0)
        return address if address in names else None

    kinds = {first: kind for first, _, kind, _, _ in all_pieces}
    holds = {first: [(role, place(target)) for role, target in held(lines_of[first], kinds[first])]
             for first in names}
    used = set(taken) | set(names.values())
    changed = True
    while changed:
        changed = False
        known = dict(names)
        for first, name in sorted(known.items()):
            if by_place(name):
                continue
            for role, child in holds[first]:
                if (child is None or child == first or child in fixed or not by_place(names[child])
                        or names[child] != known[child]):
                    continue
                candidate, count = f"{name}_{role}", 1
                while candidate in used:
                    count += 1
                    candidate = f"{name}_{role}_{count}"
                used.add(candidate)
                names[child] = candidate
                changed = True
    return names


def extract(image, out):
    """The folder's files; (the pieces, the families, {kind: [pieces, bytes]} of the pieces of a kind with a format
    written as bytes, (pieces by name, by place), {kind: [pieces, bytes]} of the code read as data)"""
    found = program(image)
    all_pieces = pieces(found, len(image))
    sorted_pointers = sorted(set(found["pointers"]))
    forms = piece_forms(image, all_pieces)
    ends = {stop: (kind, stop - first) for first, stop, kind, _, _ in all_pieces}

    def every_lines(all_pieces):
        names = data_text.Names(
            {first: (stop, name) for first, stop, _, name, family in all_pieces
             if not name.startswith("fill_") and family != CODE_READ},
            found["code_names"])
        return {first: piece_lines(first, stop, kind, image, sorted_pointers, names, ends.get(first),
                                   found["texts"].get(first, ()), forms.get(first))
                for first, stop, kind, name, _ in all_pieces}

    lines_of = every_lines(all_pieces)
    names = derive_names(all_pieces, {first: lines for first, (lines, _) in lines_of.items()},
                         found["code_names"].values(),
                         set(found["data_names"]) | {first for first, _, _, name in found["tables"] if name})
    all_pieces = [(first, stop, kind, names[first], family) for first, stop, kind, _, family in all_pieces]
    lines_of = every_lines(all_pieces)
    sections = []
    families = set()
    plain = {}
    named = [0, 0]
    code_read = {}
    for first, stop, kind, name, family in all_pieces:
        families.add(family)
        lines, formatted = lines_of[first]
        if not formatted:
            counts = plain.setdefault(kind, [0, 0])
            counts[0] += 1
            counts[1] += stop - first
        if family == CODE_READ:
            counts = code_read.setdefault(kind, [0, 0])
            counts[0] += 1
            counts[1] += stop - first
        elif family != "fill":
            named[by_place(name)] += 1
        sections.append((family, name, kind, first, stop - first, lines))
    M68000.write(out, sections)
    return len(all_pieces), len(families), plain, named, code_read


def check(image, out):
    """What does not come back the same as the ROM set's program from the folder, or is code the program does not read
    as data: [problem]"""
    found = program(image)
    pieces = M68000.read(out, found["code_names"], data_shapes.PACKERS)
    wanted, at = [], 0              # the runs between the code's, and the code read as data
    for first, stop in found["code"]:
        if first > at:
            wanted.append((at, first))
        at = max(at, stop)
    if at < len(image):
        wanted.append((at, len(image)))
    code = bytearray(len(image))
    for first, stop in found["code"]:
        code[first:stop] = bytes([1]) * (stop - first)
    for first, stop, _ in found["code_reads"]:
        code[first:stop] = bytes(stop - first)
        wanted.append((first, stop))
    problems = []
    for name, (place, data) in sorted(pieces.items(), key=lambda item: item[1][0]):
        held = [address for address in range(place, min(place + len(data), len(image))) if code[address]]
        if held:
            problems.append(f"{name} ({place:06X}): code the program does not read as data, from {held[0]:06X}, "
                            f"{len(held)} bytes")
    return problems[:20] + M68000.compare(image, pieces, sorted(wanted))


def main():
    arguments = sys.argv[1:]
    checking = "--check" in arguments
    if checking:
        arguments.remove("--check")
    out = OUT
    if "--out" in arguments:
        position = arguments.index("--out")
        out = Path(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    image = game_profile.rom.build_program(game_profile.rom.load_set(source))
    if checking:
        problems = check(image, out)
        for problem in problems:
            print(problem)
        if problems:
            return 1
        print(f"the program's data ({out}): the same as the ROM set's, byte for byte")
        return 0
    pieces, families, plain, (named, by_place_only), code_read = extract(image, out)
    print(f"{out}: {pieces} pieces in {families} files; of the {named + by_place_only} that are not fill or code read "
          f"as data, {named} with a name, {by_place_only} by their place")
    for kind, (count, size) in sorted(code_read.items()):
        print(f"  {count} {kind} pieces ({size} bytes): code the program reads as data")
    for kind, (count, size) in sorted(plain.items()):
        print(f"  {count} {kind} pieces ({size} bytes) do not follow their format: written as bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
