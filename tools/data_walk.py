"""
Name:        data_walk.py
Description: the program's data the code hands to its engines, walked from where it hands it over: the objects'
             animations (the tables of them, the streams of their parts, the poses and what a pose sets), the
             records of an object's parts, the pictures (tile maps, tile pictures and their tiles), the areas'
             backgrounds (their maps, chunks and metatiles), the palettes and the colours' effects, the
             players' animations and the sprites' streams, the scenes' objects, the texts and their fonts, the
             objects the scroll and the objects spawn (their lists, scripts and tables), the demos' inputs, the
             word maps, the scores at the start, the step records, what the rank picks, the sprite lists and
             the small tables the code indexes
Version:     0.3.0
Created:     24-11-2026
Modified:    30-11-2026
Author:      Sebastian Toyos

Usage: python tools/data_walk.py [rom folder or .zip] [--reads FOLDER]
Writes build/listing/data_walk.txt.

As TMNT's (tmnt/tools/data_walk.py): the static analysis (tools/core/m68000/analysis.py) says what the address
registers can hold where an instruction runs, and the engines take their data there (no traces: they only
measure the walk). From each start the walk reads the data as the engine does:
  animation base    the long an object keeps at +4C (013038 "move.l ($4c,A0), D7"), stored as a constant
                    ("move.l #BASE, ($4c,A0)") or as an entry of a table of them: the long before it is the
                    address of its pose table (01319E "movea.l (-$4,A5,D7.w), A5", D7 0), the one before that a
                    second pose table for the parts whose +16 has bit 4 set (D7 -4: 013192-01319C); from the base
                    on, the addresses of its animations by the animation's number at +13 (013042-013048).
  animation         the address of a stream for each of the object's parts (+21 of them, 0x80 bytes apart:
                    013056-013068), a long each with its top byte masked off (013088-01308A), or a negative word
                    for a part with no stream (01307A "tst.w (A3)+", 01307C "bmi $1309a"). The code never says how many
                    parts: an animation's entries end at the first stream it points at, a table or anything walked
                    (not at the next animation: they share tails, one starting 4 bytes into another). One base
                    serves objects of different parts (03820A's 038282 has one, 0383E0 two, most three).
  animation stream  (01306E, from 0130B4) a step is two bytes: a delay and a pose (the pose's number in the pose
                    table: 013168 "move.b D2, ($1a,A4)", then 013184), or 0 and a command whose bits say what
                    follows: bit 3 a word, the animation the object starts over with (0130D2; the stream ends
                    there); bit 4 a word, two bytes and a word (0130EA-0130F8), then two bytes if bit 7 of the
                    word's low byte is set, two if bit 6, and a word if either (0130FC-013128); bit 5 a handler's
                    address (013142, 013146 "jsr (A5)") and the arguments it reads (HANDLERS); bit 6 the address
                    the stream goes on from (013152 "movea.l (A6), A6": it ends there); else a delay and a pose
                    (013164), and a 0 delay ends the stream (0130A4: a part whose delay is 0 never steps on). Bit 7
                    holds the part until the object lets it go (01315E; 013638 clears it, which only five objects
                    call): the stream goes on after it unless what follows is an animation, a table of them or a
                    stream an animation points at (most streams end with a hold, and their animation follows).
  pose table        the addresses of the poses by their numbers (0131AA), on past the highest a stream shows
                    as far as a pose it points at, anything walked or a long that is no pose's address. Some end
                    with object links: the address of the next object's base less 4, which no code reads.
  pose              (013184) a count and a byte (0131AE, 0131B8), then seven arrays: their addresses (the count
                    positive), or the arrays themselves, the count's entries each (negative, its negation the
                    count: 013322). An entry is, by the addresses' order, a byte, a byte, a word, a byte, two
                    bytes, a byte and four bytes; inline the two bytes come after the byte that follows them
                    (0133B6-0133C0). The entry read is the part's direction (+26, less the pose's byte) scaled by
                    the count's record in DIRECTION_STEPS (0131C2-0131E6): 2, 4, 8, 16 or 32 entries for those
                    counts, the first for any other (a shift of 8). With a 0 count it is the one the part's +25
                    says from its pose before (0131C0 "beq $131ea" skips setting it): the walk takes the first.
                    The arrays are packed: each runs to the next thing walked, and the bytes up to it that no pose
                    reads are its unused entries (no more than 32, nor past a place the code names). The few bytes
                    between the poses' data that nothing names are unused pose data (the report lists them).
  part records      what 013CDC reads from A6, 8 bytes a part (013CE6-013CFC), as far as the next thing walked or
                    the script of steps 013D4C takes after them; then, where the code calls 013D08 next, its 4
                    words by the difficulty, which end the records.
  pictures          the tiles of 32 bytes the code copies into the K052109's tile RAM by a picture's indexes:
                    a tile picture (05A654: a 20-byte header, then rows of a byte a tile, a word apart more than its
                    columns), a byte picture (00C370: a 14-byte header and its cells), and an RLE map (00C506: its
                    own commands, rle_stop). Their sources: the protection's records (bit 7 of +8 and +9: a tile
                    picture, else a map, at +12 and +16), 05A4A0's and 05AD9E's records (MAP_RECORDS), the lists
                    05C10A draws as the screen scrolls (SCROLL_LISTS), the picture scripts 00C75C starts (each step
                    a byte picture at the script's base plus a word), and the maps the code passes in A6. The maps
                    no source reaches between the ones the walk does are walked too (unreached_maps), and the few
                    bytes between pictures' data that nothing names are unused picture data.
  areas             the backgrounds of the 8 areas, a record each (AREA_TABLE, 114 bytes, copied by 04DB9A), two
                    layers each (AREA_LAYERS): a map of bytes or words (the flags' bit 1), the entries naming
                    metatiles of 32 bytes (16 tiles: 04EE94 copies a column of 4 words), in the program from the
                    record's +98 to its +34 (the bound 04EE86 checks, +42, is the same), or built in RAM (04F3C2)
                    of chunks of 8 by 8 entries there by a list of a byte a chunk, the layer's width of them a row
                    and as many rows as 256 pixels of its length (+2, +4) take. The metatiles a layer's set holds
                    are as many as its highest entry names (and up to the next layer's set, the ones after it no
                    map names); a word entry's bits 9-15 name a record of 16 attribute bytes (ATTRIBUTES), each a
                    word's number (ATTRIBUTE_WORDS). The lists +10, +14, +90 and +94 point at end with a position
                    of FFFF: the steps of a layer's scroll, 14 bytes, and the objects the area places, 8.
  palettes          16 colours, 32 bytes, by lists of their addresses: a palette record (00D04E, in A6) is a
                    word of bits and a list for each of bits 0-3 (8, 8, 8 or 32 palettes); the areas' are loaded a
                    step a frame (PALETTE_STEPS), and 05BED0 picks from records of 6 bytes (PALETTE_RECORDS).
                    A fade (FADES) names palettes and the colours they fade to, a colour cycle (00CDE0) a colour
                    and its steps (CYCLES); the areas' have tables of their own (AREA_FADES, AREA_CYCLES). The
                    palette records no code passes between the ones it does are walked where one fits its gap
                    (unreached_palettes), and the palettes no list names are unused palette data (every word a
                    colour, UNUSED_PALETTES), as are the step lists' longs no step reads.
  players           (05535C, the other engine of +4C) each player's record (PLAYERS) points at its animations,
                    a word of parts less one and 6 bytes a part, and its scripts, steps of two words; a sprite's
                    stream (058B2E) is steps of a byte, a delay and a part, passed in A1 or by a table of them.
  scene objects     (05BF00, 05BF08) a list in A3 of objects, a word less one and 8 bytes each: a position and a
                    script, steps of flags and a delay, then the address it goes on from (bit 6), a sound's word
                    (bit 5), nothing more (bit 7, its end) or a frame's number (05BFBC). The frame is a record of 8
                    bytes in the table the scene keeps at $10615C (FRAMES): the code stores it where the scene
                    starts and passes the lists from other routines (the protection's handlers among them), so a
                    list goes with the table nearest it (each scene's data is together), and a table runs to the
                    highest frame its lists' scripts show. A list no code passes that ends where one it does starts
                    is walked too (unreached_object_lists: 070BDE, whose scripts show 07086E's last 12 frames).
  texts             segments: the address in the layer RAM a segment starts at, an attribute, then characters up
                    to $2F (another segment follows) or $3F (the end); some readers take a second byte, the font,
                    after the first attribute (0093A8), and one no address (0093AA). Their sources: the tables the
                    routines index (TEXT_TABLES), and what the code passes in A6 to the readers (TEXT_READERS), an
                    address or an entry of a table of them (as the analysis tells). The characters less $30 index a
                    font (FONTS: 4 bytes a character, or 8), each as far as the next or the code. The boot's
                    (BOOT_TEXTS) start every segment with a word, the place, and a word, the attribute.
  spawns           the objects the scroll brings in (012908, a frame): by the area, a list for each of the two
                    layers' scrolls and the shift of its positions (SPAWN_LISTS, SPAWN_SHIFTS), entries of a
                    position and a type in the positions' order, up to one the scroll never reaches (SPAWN_END). The
                    type picks a spawn script by its sign (SPAWN_SCRIPTS): flags, the steps' count and the first
                    wait, then steps a wait apart, each a kind, a type and a position, or a handler's number; the
                    types no list has point at a 0 word. A record of 10 bytes spawns one object when the screen has
                    not scrolled for a time (TIMED_SPAWNS).
  child scripts     the objects an object spawns (013D4C/013D4E, from A6, a table of them or the record of a pool
                    step, SCRIPT_STEP): steps of 8 bytes, the end (2 bytes), a jump (6) or a kind, a type, a word and
                    the child's offsets. Most have no end step (the object stops running them, or passes them one step
                    at a time): a script ends at the first step that is code, names no slot record or no type, or is
                    a place the code names that starts no script. The engine reads the wait of the step after the
                    one it takes, a byte of the code where that follows the script: those bytes are not data (no
                    span has them), and the walk keeps them apart, by what reads them (code_reads, walk_child_waits).
  object tables     what the spawns read: the RAM slots of each kind of object (OBJECT_SLOTS), a byte by the signed
                    type (TYPE_TABLES: the slots it takes, and 0145BA's) and 256 directions (VECTORS, 014912).
  demos             by the demo, a record and each player's input stream, pairs of an input and its frames with no
                    end: a stream runs to its last pair that is not 00 00, and the zero pairs after it up to the next
                    are unused demo inputs (the demo's time never gets there).
  word maps         pairs 008A06 and 004854 write to the layer (FE a row, FF the end), and the ones after them no code
                    passes (unreached_word_maps).
  scores            the 10 at the start (SCORES), a long each and its 8 bytes.
  step lists        013024's (STEP_LISTS, by an object's number): a long, the base of the steps' records in the pool,
                    and a word by the object's +71, a record's offset from it; the lists of a base lie right before it.
                    A record is a handler and what it reads from A2: as far as the handler's records are apart at the
                    least (STEP_ARGUMENTS where that is not it), the next named record, or a long that is a handler
                    (a record no list names starts there); the records no list names that follow are unused steps.
  rank              $104310, 0 to 15 (011D3A makes it from RANK_BASES and RANK_STEP_TABLE), picks a pair of bytes, a
                    byte or a word: the part records' blocks (RANK_FIELDS; at +24 013A76's lists, a count and 6 bytes
                    each), the pairs RANK_READERS and RANK_STEP's steps read; the blocks between them no record
                    names are unused rank data.
  sprite lists      0034A6's, a word of records of 14 bytes it copies to the sprites; the words 002684 queues up
                    to FFFF (and the lists of both no code passes after the ones it does); the checksum test's 4
                    areas and their sums (CHECKSUMS); 05C152's sequences, a word of frames and a handler a step up to
                    FFFF; the players' offsets (PLAYER_OFFSETS: 4 longs, a player's records of 6 bytes each); 4-word
                    boxes (BOXES).
  small tables      the ones the code indexes by a value it bounds, each whole (SMALL_TABLES).
The walk is right when every byte the engines' instructions read in the scenarios is in what it walked: with
--reads (the reference's rom_reads.txt, kref --rom-reads) the report lists the ones that are not, and the bytes of
code that any instruction but the boot's ROM test reads as data and code_reads does not have.
"""
import sys
from bisect import bisect_right
from collections import Counter, defaultdict
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)
from m68000 import analysis as m68000_analysis  # noqa: E402

ROOT = game_profile.ROOT
BASE_FIELD = 0x4C               # an object's animation base
MAX_ANIMATIONS = 256            # a table of more animations than this is none
MAX_PARTS = 16                  # an animation of more parts than this is none
MAX_STREAM = 0x1000             # a stream longer than this is none
POSE_ENTRY = (1, 1, 2, 1, 2, 1, 4)      # the bytes of an entry of a pose's arrays, by their addresses' order
POSE_INLINE = (1, 1, 2, 1, 1, 2, 4)     # and inline
# the tables the engine reads by an index, at the length their data has: an add and a shift for each pose count
# (0131C2 "lea $13460.l, A6", 0131CC "lsl.w #1, D7", 0131E0 "add.b (A6)+, D7", 0131E4 "lsr.b D6, D7"), 48 of them up
# to the next table; and a word for each scale byte, 2048 over it up to 1FF (0132D0 "lea $134c0.l, A6" by the part's
# +F, 013668 by a stream's bytes), 136 of them up to the code at 0135D0
DIRECTION_STEPS = 0x013460
FIXED = ((DIRECTION_STEPS, 48 * 2, "direction steps"), (0x0134C0, 136 * 2, "scale table"))
DIRECTIONS_MOST = 32            # the most entries an array has (a count of 32: a shift of 3)
LEFTOVER = 128                  # the most bytes between two things of a family's data the walk takes as unused data
LEFTOVER_FAMILIES = {"pose": ("pose", "pose array", "pose table"),
                     "picture": ("picture header", "picture indexes", "tiles", "tile map", "scroll list", "picture script"),
                     "palette": ("palette record", "palette list", "palettes", "palette steps", "palette table", "fade",
                                 "colour cycles", "colour cycle"),
                     "sprite": ("player records", "player animation table", "player animation", "player script table",
                                "player script", "sprite stream table", "sprite stream"),
                     "object": ("object list", "object script", "object frames"),
                     "text": ("text table", "text", "font table", "font"),
                     "rank": ("rank pairs", "rank bytes", "rank words", "direction offsets", "part sprites")}
# whole palettes between the palettes' data that no list names (06DD5C's 24, 06E3BC's 8), every word a colour (bit 15
# clear), up to this many
UNUSED_PALETTES = 32
MASKS = ("andi", "ori", "eori", "and", "or", "eor")
PART_RECORD = 8
PART_RECORDS = 0x013CDC         # an object's part records from A6 (020A36 "lea $20a80.l, A6", 020A3C "jsr $13cdc.l")
# the entries of the engine whose data usually follows the part records, a child script of 8-byte steps from A6
# (020A46 "lea $20a98.l, A6", 020A4C "jsr $13d4c.l"; 013D50 "move.l A6, ($44,A4)"): where the records end
SCRIPTS = (0x013D4C, 0x013D4E)
# a word by the difficulty, read from where 013CDC leaves A6, right after the records, when the code calls it next
# (02197A "jsr $13d08.l"; 013D0A "move.b $1041a1.l, D7", 013D12 "subq.w #1, D7" above 0, 013D16 "move.w (A6,D7.w),
# D7"): 4 words, which end the records
DIFFICULTY_WORDS = 0x013D08
DIFFICULTIES = 4
# the handlers a stream calls (013146 "jsr (A5)") and the bytes of arguments each reads from A6 after its address;
# the ones not here read none
HANDLERS = {
    0x013668: 2,    # 013670 "move.b (A6)+, D7", 01367C "move.b (A6)+, D7"
    0x013688: 2,    # 013688 "move.w (A6)+, D7"
    0x013690: 2,    # 013690 "move.w (A6)+, D7"
    0x0136E2: 2,    # 0136E2 "move.b (A6)+, D7", 0136EA "move.b (A6)+, D7"
    0x0136F4: 2,    # 0136F4 "move.b (A6)+, D7", 0136FC "move.b (A6)+, D7"
    0x013706: 2,    # 013706 "move.w (A6)+, D7" (013708 "movea.l A6, A5" ... 013710 "movea.l A5, A6")
    0x013714: 6,    # 013714 "move.w (A6)+, D7", 01371E "movea.l (A5)+, A6" (a long), 013726 "movea.l A5, A6"
    0x01372A: 2,    # 01372A "move.w (A6)+, D7"
    0x013732: 2,    # 013732 "move.w (A6)+, D7"
    0x01374A: 2,    # 013750 "move.w (A6)+, D6"
    0x0137C4: 2,    # 0137CA "move.w (A6)+, D6" (no stream kref saw calls it: the walk found it, as the ones below)
    0x023D3C: 2,    # 023D42 "move.w (A6)+, D6"
}
HANDLERS_WITHOUT_ARGUMENTS = (0x013652, 0x01369A, 0x0136A2, 0x0136AA, 0x0136B2, 0x0136BA, 0x0136C2, 0x0136CA, 0x0136D2,
                              0x0136DA, 0x01373A, 0x013742, 0x023DB0, 0x023DB4, 0x023DBA, 0x0247FA, 0x025A44, 0x025A4C,
                              0x025A5A, 0x028506, 0x028580, 0x02B314,
                              # no stream kref saw calls these: the walk found them in the streams that do
                              # (data_walk.txt's handlers not in HANDLERS), and each decodes to a few
                              # instructions on the part (A4) or its object (A0) and an rts
                              0x013818, 0x0260DC, 0x026908, 0x02859A, 0x028BD0, 0x028BD6)
# a handler that picks the part's next step from a table by its object's +9A less 8, a word each, and goes on from
# there (013838 "movea.l (A6)+, A6", 01383C "adda.w D7, A6", 01383E "lea ($4,A7), A7" drops its return, 01384E
# "bra $13168"): the stream ends after its table's address
CHOICE_HANDLER = 0x01382E
# the tables of records with a base the code reads with (An)+, which the analysis does not follow: (table, records,
# record's bytes, the base's offset in it)
BASE_RECORDS = (
    # 007DBC "lea $7dea.l, A3", 007DC8 "movea.l (A3,D7.w), A3" by +22: two records of three words and the base
    # (007DD2-007DDC, 007DE0 "move.l (A3)+, ($4c,A0)"), 007DF2 and 007DFC, right after the table
    (0x007DEA, 2, 10, 6),
)
SECOND_POSES = 0x013688         # the handler that sets bits of a part's +16 from its word (01368A "or.b D7, ($16,A4)")
SECOND_POSES_BIT = 0x10         # bit 4: the part takes its poses from the second pose table
# the instructions of the engines whose reads the walk answers for
BASE_READS = (0x007DE0,)     # the (An)+ reads of BASE_RECORDS' bases
# the players' +4C, which is no base of this engine's (the long before it is no address: 05EA5C holds 0024007F) but
# what another reads (05535E "movea.l ($4c,A0), A6"): 04F86C-04F880 copy five longs of the player's record at 06798E
# and on (04F5D2 "lea $6797e.l, A1"), the fourth to +4C
OTHER_BASES = (0x04F87C,)
# ---- pictures ----
# the protection's records (symbols.txt), 24 bytes: bit 7 of +8 and +9 say whether +12 and +16 are a tile picture's
# header or an RLE map (05A5A8-05A5C2, 05A5D8 "movea.l (A6)+, A4", 05A5DA "movea.l (A6)+, A5", 05A622-05A62E: 05A640
# draws +12 with +8's bit, then +16 with +9's; 05A648 "btst #$7, D1", 05A64E "jmp $c506.l"), FFFFFFFF none
PICTURE_RECORDS = "protection_records"
NO_PICTURE = 0xFFFFFFFF
TILE_HEADER = 20                # a tile picture's header (05A654-05A664)
TILE = 32                       # a tile's bytes (05A67C "lsl.w #5, D6")
MAX_MAP = 0x4000                # an RLE map longer than this is none
BYTE_PICTURE_HEADER = 14        # 00C370's: three longs, the columns and the rows
PICTURE_SCRIPT = 0x00C75C       # a picture script's first step (05A6F2 "lea $6fcb6.l, A6", 05A6F8 "jmp $c75c.l")
RLE_MAP = 0x00C506              # an RLE map the code passes in A6 (05AD2A "lea $a56a4.l, A6", 05AD30 "jsr $c506.l")
MAX_SCRIPT = 0x400              # a picture script longer than this is none
# a picture script no code starts (no instruction names it and no long holds it): its base 069B4A, four steps of 6
# frames through the byte pictures there, each of 16 cells by the word map at 0A6880 (symbols.txt), then a jump to
# the first; it follows area 7's scroll steps
UNSTARTED_SCRIPTS = (0x069B36,)
# where 05C10A and 05C0F4 keep their place in a scroll list (05C10A "lea $106032.l, A2", 05C0F6 "lea $106036.l, A2",
# 05C148 "move.l A1, (A2)")
SCROLL_LISTS = (0x106032, 0x106036)
# the tables of records whose data fields (symbols.txt's data=) are RLE maps: 05A4A0's and 05AD9E's
MAP_RECORDS = ("protection_maps", "protection_map_records")
NAMES = (PICTURE_RECORDS,) + MAP_RECORDS        # what the walk takes from symbols.txt
SEARCH_BACK = 6                 # how many instructions before a call its arguments are looked for
# ---- the areas' backgrounds ----
# the areas' records by the area's number at $104300 (04DB9A "lea $6917a.l, A6", 04DBAA "movea.l (A6,D7.w), A6"),
# 114 bytes each, which 04DB9A copies to $106008 on (04DBAE-04DCD4); the table ends where the first record starts
AREA_TABLE = 0x06917A
AREA_RECORD = 114
# each record's two layers (the first's field, the second's): the flags' nibble (+0's low, high: the shift; bit 1 a map of words,
# 04EF0A "btst #$1, D5", else of bytes), the width in chunks (+1, +6: 04EAF8, 04F3CE), the length in pixels (+2, +4:
# its rows of chunks, 256 pixels each, 04F3D4), the metatiles (+18, +22 -> $10603A, $10603E: 04EF1C "movea.l A0, A5",
# 32 bytes an entry, 04EF20), the map the engine reads (+26, +30 -> $106092, $106096: the map in the program, or in
# RAM, where 04F3C2 builds it of chunks), where the map's data ends (+34, +38, which no code reads) and where the map
# the engine reads ends (+42, +46 -> $106082, $106086: 04EE86 "cmpa.l A3, A2"), the map's data (+98, +102 -> $1060EE,
# $1060F2: the map itself, or its chunks of 8 by 8 entries, 04F43A-04F454), and the chunks' list (+106, +110 ->
# $1060E6, $1060EA: a byte a chunk, the width of them a row, 1 the first chunk and 0 none: 04F3E8-04F426)
AREA_LAYERS = ((0, 1, 2, 18, 26, 34, 42, 98, 106), (4, 6, 4, 22, 30, 38, 46, 102, 110))
CHUNK = 64                      # a chunk's entries (04F426 "subq.l #1, D7", 04F428 "lsl.l #6, D7")
METATILE = 32                   # a map entry's 16 tiles (04EF20 "lsl.w #5, D6"): 4 words for each of 4 columns
METATILE_MASK = 0x1FF           # of a word entry (04EF12 "and.w #$1ff, D6"); bits 9-15 its attributes' record
UNUSED_METATILES = 16           # the most metatiles after a layer's highest that the walk takes as its unused ones
# the attributes of a word entry's metatile, 16 bytes by bits 9-15 (04F0B4 "lea $5e1da.l, A0", 04F204-04F216;
# 05A094 "lea $5e1da.l, A4", 05A0EC-05A0FE), and a word for each of their bytes (05A102 "lea $5e9da.l, A4",
# 05A108-05A10E; 05A174-05A180)
ATTRIBUTES = 0x05E1DA
ATTRIBUTE_RECORD = 16
ATTRIBUTE_WORDS = 0x05E9DA
# the lists each record's +10 and +14 (-> $10608A, $10608E) and +90 and +94 (-> $10610C, $106110) point at, until a
# position of FFFF: 14 bytes a step of the layer's scroll (04DF6C-04DFCA, 04E118-04E172, "cmpi.w #-$1, D3") and 8 an
# batch of animated tiles (05CB9C-05CC04: the scroll's progress it is due at, x, y and the offset of its batch in
# 068996's, not walked)
AREA_LISTS = ((10, 14, "scroll steps"), (14, 14, "scroll steps"), (90, 8, "area animated tiles"),
              (94, 8, "area animated tiles"))
END_OF_LIST = 0xFFFF
# ---- palettes ----
# a palette record (00D04E "move.w (A6)+, D4"): a word of bits, then for each of bits 0-3 it has, in their order, the
# address of a list of the addresses of palettes of 16 colours (00D0AC "movea.l (A6)+, A5", 00D0AE "movea.l (A5)+, A3",
# 00D0B0-00D0BE: 32 bytes), as many as the bit's part of the palette RAM takes (00D050-00D094: bit 0 $140000, 1
# $140800 and 2 $140A00 8, bit 3 $140400 32); bit 4 reads nothing (00D120 fills $140C00 with one colour)
PALETTE_COPIER = 0x00D04E
PALETTES_BY_BIT = (8, 8, 8, 32)
PALETTE = 32
# the areas' palettes, loaded a step a frame by the area's number at $104300: 00CFC2 by 00D3C2's table, 00D008 by
# 00D18A's, each entry the address of the steps' lists (00CFF0 "adda.w D7, A6": step k's at +4k), and the step's bit
# from a table by the step (00CFD6 "lea $d000.l, A4": bits 0-3; 00D01C "lea $d046.l, A4": bits 1-4, the last none)
PALETTE_STEPS = ((0x00D3C2, 0), (0x00D18A, 1))
STEPS = 4
# the bits of the steps (00CFEA, 00D030), and the palette RAM's banks the fades and the cycles name by 2 bits (00CD22
# "lea $ce52.l, A5", 00CE32; 00CD30, 00CE42 "movea.l (A5,D7.w), A5"): 4 of 6, up to the code at 00CE6A
STEP_BITS = ((0x00D000, 8, "palette step bits"), (0x00D046, 8, "palette step bits"), (0x00CE52, 6 * 4, "palette banks"),
             (0x05C358, 6 * 4, "palette banks"))
# 05BED0's records by an index (05BED0 "lea $6d6c0.l, A6", 05BED8): 4 palette records of 6 bytes, by the step
# (05BEE4 "mulu.w #$6, D7"), each of one bit; the table ends where the first entry starts
PALETTE_RECORDS = 0x06D6C0
PALETTE_RECORD = 6
# a fade (00CCA0, the record in A6): a word of palettes, 0 none (00CCA4), a word of the steps' shift, then for each
# palette a word (bits 8-9 the bank in 00CE52's table, the low byte the palette: 00CD22-00CD3C) and the address of the
# 16 colours it fades to (00CCC4 "movea.l (A3)+, A6", 00CCCC "move.w (A6)+, D4" 16 times)
# 05C292 reads the same, with bits 8-10 its bank in 05C358's table (05C312 "lea $5c358.l, A5", 05C318-05C320): 6, up
# to the code at 05C370
FADES = (0x00CCA0, 0x05C292)
FADE_ENTRY = 6
# colour cycles (00CDE0, the record in A6): a word of scripts, 0 none (00CDE0), then their addresses (00CDEE); a
# script is a word (bits 12-13 the bank, 0-11 the colour: 00CE32-00CE4E), then steps of 4 bytes: flags, a delay and
# a colour (00CF02-00CF0C), or 6 for a jump (bit 6: the address after the flags' word, 00CEE8 "movea.l ($2,A6),
# A6"; 00CE0E in the first step); bit 7 ends (00CEDC) and bit 5 holds (00CEF4), two bytes, bit 4 turns the script around
# (00CEFC, 00CF0E-00CF1C: it steps back over its steps); 00CE6A stops a record's cycles, reading their words
CYCLES = (0x00CDE0, 0x00CE6A)
CYCLE_STEP = 4
# the areas' fade and cycles, by the area's number at $104300 (004D78 "lea $d8e2.l, A6", 004D8C "jmp $cca0.l";
# 00CDC4 "lea $d16a.l, A6", 00CDDC "bra $cde0")
AREA_FADES = 0x00D8E2
AREA_CYCLES = 0x00D16A
# ---- the players ----
# the players' records (04F5D2 "lea $6797e.l, A1"), 30 bytes, up to the first: 04F86C-04F880 copy five longs from +10,
# +22 to +4C, the player's animations by their number (05535E "movea.l ($4c,A0), A6", 055364/05555A "movea.l
# (A6,D0.w), A6"), and +26 to +A4, its scripts by a byte (05526E "movea.l ($a4,A0), A2", 055272)
PLAYERS = 0x06797E
PLAYER_RECORD = 30
PLAYER_ANIMATIONS = 22
PLAYER_SCRIPTS = 26
# a player's animation: a word, its parts less one (055560 "move.w (A6)+, D2", 0555EA "dbra D6, $5556a"), then 6 bytes a
# part: flags, a byte, a sprite's word, and two offsets (05557E, 05565E, 055688, 055632, 055644)
PLAYER_PART = 6
# a player's script: steps of two words, the animation's number and a delay with flags (055328, 05532A); bit 6 of
# the second's low byte: the address of the next step follows (055330 "btst #$6, D1", 055336 "movea.l (A6), A6").
# A table of them ends at its lowest entry above it: the other players' tables name player 0's scripts too
PLAYER_STEP = 4
MAX_PLAYER_SCRIPT = 0x400
# one sprite's stream (058B2E, from A1; 058B2A "movea.l ($1c,A0), A1" goes on): two bytes, FF its end (058B32) and
# 80 a jump to the long after them (058B38, 058B3E "movea.l (A1), A1"), else the second the delay and a part as a
# player's (058B5E, 05565E, 058B84, 058B8C): 8 bytes a step. The code passes its address, or an entry of a table
SPRITE_STREAM = 0x058B2E
SPRITE_STEP = 8
MAX_SPRITE_STREAM = 0x400
# the tables of them (first, records, a record's bytes, its stream's long at the end): 8 by ($cc,A0) at 067364 and
# 067384 (059290 "lea $67364.l, A1", 0592E6 "lea $67384.l, A1", 05936E "andi.w #$1c, D2", 059372 "movea.l (A1,D2.w),
# A1"), 16 by two indexes at
# 0673A4 (059EDE-059EFC), and 16 records of a word and a stream by ($26,A0) at 058EDA and 058F3A (058CA0-058CC8)
SPRITE_STREAM_TABLES = ((0x067364, 8, 4), (0x067384, 8, 4), (0x0673A4, 16, 4), (0x058EDA, 16, 6), (0x058F3A, 16, 6))

# ---- the scenes' objects ----
# a list of objects in A3 (05A808 "lea $69bc2.l, A3", 05A80E "jsr $5bf00.l"; 05BF08 after setting A4 and D6): a word,
# the objects less one (05BF08 "move.w (A3)+, D7", 05BF36 "dbra D7, $5bf0a"), then 8 bytes an object: a word each of its
# position (05BF0A, 05BF0E) and its script's address (05BF18 "movea.l (A3)+, A6")
OBJECT_LISTS = (0x05BF00, 0x05BF08)
OBJECT = 8
# an object's script (05BFBC): two bytes, flags and a delay (05BFBC, 05BFBE); bit 6 the address it goes on from
# (05BFC6 "movea.l (A6), A6"), bit 5 a word for 00B18C (05BFD0, 05BFD6), bit 7 its end (05BFE8: the step stays), else
# a word, the frame's number (05BFEE) in the table at $10615C (05BFF0 "movea.l $10615c.l, A5", 05BFF6 "lsl.w #3, D2"):
# 8 bytes a frame (05BFFC-05C01C), the table stored where a scene starts (05B660 "move.l #$7086e, $10615c.l")
FRAMES = 0x10615C
FRAME = 8
MAX_OBJECT_SCRIPT = 0x400
MAX_UNREACHED_OBJECTS = 64      # the most objects of a list no code passes

# ---- the texts ----
# the tables of texts the routines index before they read one: 008CF4 "lea $9c0a.l, A6" (008D02 "movea.l (A6,D7.w),
# A6", then 008D06; 008D38 the same for 008D40), 00863A "lea $999a.l, A6" (008648, then 008652) and 008FF4 "lea
# $9d74.l, A6" (00901A, then 00901E; 009346 the same for 00934A); with the form of their texts' first segment
TEXT_TABLES = ((0x009C0A, 0), (0x00999A, 0), (0x009D74, 0))
# the routines that read a text from A6 and its form: 0 a long and a byte (008D06 "movea.l (A6)+, A4", 008D08 "move.b
# (A6)+, D6"), 1 a long and two bytes (0093A8, 0093AA "move.b (A6)+, D4", 0093AC "move.b (A6)+, D5"), 2 the two bytes
# alone (0093AA); after a $2F every segment is form 0 (009030 "beq $901e", 00935C "beq $934a")
TEXT_READERS = ((0x008D06, 0), (0x008D40, 0), (0x008652, 0), (0x00901E, 0), (0x00934A, 0), (0x0093A8, 1),
                (0x0093B0, 1), (0x0093AA, 2))
# the fonts' table (008FFA "lea $90e4.l, A5", 009008 "movea.l (A5,D5.w), A5"; 0093B8, 0093D4): font 0 of 4 bytes a
# character (009050 "lsl.w #2, D6"), font 1 of 8 (009082 "lsl.w #3, D6"), each as far as the next or the code
FONTS = 0x0090E4
FONT_COUNT = 2
TEXT_RAM = range(0x600000, 0x608000)    # where a text's segments are drawn (the K052109's layers)
MAX_SEGMENT = 64                # a segment of more characters than this is none
# ---- spawns ----
# by the area ($104300), the lists of the two layers' scrolls, $106032's and $106036's (012780 "lea $16d9c.l, A6",
# 01278E "lsl.w #3, D7", 012790 and 012798 a long each), and the shift of each list's positions (0127A0 "lea
# $16ddc.l, A6", 0127B0 and 0127B8 a byte each)
SPAWN_LISTS = 0x016D9C
SPAWN_SHIFTS = 0x016DDC
AREA_COUNT = 8
# an entry is a word, the position in its bits 6-15 (012842-01284A), and a word, the type in its bits 6-15 (signed:
# 0128DC-0128E2) and flags in the rest (bits 0-3 of +3 the difficulty or the players it needs: 012854-012898); the
# entry whose position has all of SPAWN_END's bits ends the list (the scroll never gets there: 012850 "bcs $128fe")
SPAWN_ENTRY = 4
SPAWN_END = 0xFFC0
# the spawn scripts by the type (01293A "lea $15fec.l, A5", 012942 "move.w ($16,A3), D7", 012946 "lsl.w #2, D7",
# 012948 "movea.l (A5,D7.w), A5"): 128 longs below the base and 128 from it. A script is two bytes of flags, a word
# whose low byte counts the steps, and the first wait (01294C-0129F6); then the steps, a wait between two (012AC4):
# a kind, a type and three bytes of the place (012A92-012A9C; 012B68 reads the last two), or with a 0 type a kind, 0
# and the number of a handler of 012AF0's (012ADC-012AEC); the types no list has point at a 0 word (016924, 016D9A)
SPAWN_SCRIPTS = 0x015FEC
SPAWN_TYPES = 128
SPAWN_HEADER = 5
# one spawn when the screen has not scrolled for a time (012F74 "lea $161ec.l, A5" ... 012FAA "lea $16214.l, A5"): a
# record of two words of position, a byte and a step (012E42-012E6C)
TIMED_SPAWNS = 0x012E42
TIMED_SPAWN = 10
# the RAM slots of each kind of object, two longs (012B70 "lea $13fb4.l, A6", 012B78 "andi.w #$f, D7", 012B7E,
# 012B82), as far as the code
OBJECT_SLOTS = 0x013FB4
OBJECT_SLOT = 8
# a byte by an object's signed type, from the base less 128: the slots it takes (012B92 "lea $15128.l, A6", 012B98
# "ext.w D1", 012BA2 "move.b (A6), D2"; 0 for no type: TYPE_COUNTS), and 0145BC's (0145C8 "move.b (A6,D7.w), D7")
TYPE_TABLES = (0x015128, 0x015228)
TYPE_COUNTS = 0x015128
# 256 directions, a word of x and one of y each (014912 "lea $14942.l, A6", 014918-01491E the direction times 4)
VECTORS = 0x014942
VECTOR_COUNT = 256
VECTOR = 4
# a step of 013024's pool that starts the child script its record holds after it (024320 "movea.l (A2)+, A6", 024326
# "jsr $13d4c.l")
SCRIPT_STEP = 0x024320
# a child script's step (013D7A-013DA8): flags (bit 7 the end, which is 2 bytes; bit 6 a jump to the long at +2, 6
# bytes; bit 4 which routine spawns, 013DB4 or 013EB6), the next step's wait (013DA8 "move.b ($1,A5), ($3a,A4)"), a
# kind (OBJECT_SLOTS), a type, a word and the child's offsets from its parent (013E36-013E5E)
CHILD_STEP = 8
# 013D4C and 013D4E keep the first step's wait (013D54 "move.b ($1,A6), ($3a,A4)") and go on into 013D5E, which takes
# one off it (013D70 "subq.b #1, ($3a,A4)", 013D74 "beq $13d7a"): a first step with a wait of 1 is taken in that same
# call, and the wait of the step after it is read there, whether or not its object had a slot (013DA0 "bcs $13da4",
# 013DA2 "clr.b D0", 013DA4 "lea ($8,A5), A5", 013DA8 "move.b ($1,A5), ($3a,A4)"). The steps after the first are only
# taken by 013D5C, which four places call (0212F2, 028B14, 041980, 041E14), all with scripts that end with an end or
# a jump: a byte of code read so stays in the object's +3A, and nothing counts it down
CHILD_WAIT = 1
# a start the code can pass and nothing shows it does: the byte of code after it (0205C7) is not one the program is
# known to read. 02059C passes 0205BE when the object's +2B is not 0 (0205A2-0205A8), in the state 14 of 01E9C6's
# objects (01FED8, 01E9FA's entry). That state comes only from the first step of the step list -31 (01B318: 029180
# sets +2A to 14), which sets +2B to 1 only for an object at x 100 or more (029168-029178), and no state of 01FED8's
# changes it. Two spawn scripts name that list: -55, whose objects come from the left (bit 3 of its first byte:
# 012986-012990), in area 5's spawn list (the stage6 scenario runs 02059C, and never 0205A8), and -54, whose objects
# come from the right, in no spawn list
CHILD_UNPROVEN = {0x0205BE}
# the boot's ROM test reads all of the program (001C3E "move.b (A5), D5")
ROM_TEST = 0x001C3E
# ---- the demos, the word maps and the scores ----
# a long by the demo's number, its record of 10 bytes (00316E "lea $324a.l, A6", 003176 "move.b $104195.l, D7",
# 00317E "movea.l (A6,D7.w), A6", 003182-0031DA), and by the demo the input stream of each of the four players
# (0031E8 "lea $3266.l, A6", 0031F0-003208): pairs of an input and the frames it lasts (0064C4 "move.b (A6)+, D0",
# 0064C6 "move.b (A6)+, $104178.l"), with no end (the demo's time ends it): a stream runs to its last pair that is not
# 00 00 before the next stream or the next thing, and the zero pairs after it (no input for 256 frames each) are unused
DEMOS = 0x00324A
DEMO = 10
DEMO_INPUTS = 0x003266
DEMO_PLAYERS = 4
MAX_DEMO_INPUTS = 0x800
# a map of pairs of bytes that 008A06 writes to the layer at A4 from A5 (008A08 "move.b (A5)+, D6", 008A0A "move.b
# (A5)+, D7"): a second byte FE starts a row (008A0C-008A16), FF ends the map (008A1A); 004854 writes the same from A6
# (004858 "move.b (A6)+, D7", 00485A "move.b (A6)+, D6", 00485C "cmpi.b #-$1, D6", 004862 "cmpi.b #-$2, D6")
WORD_MAP = 0x008A06
WORD_MAPS = ((WORD_MAP, "A5"), (0x004854, "A6"))
MAX_WORD_MAP = 0x400
# the scores at the start, 10 longs (00AC22 "move.w #$9, D4", 00AC26 "lea $ac54.l, A6", 00AC30 "movea.l (A6,D7.w),
# A6") and the 8 bytes each points at (00AC34-00AC42: three letters, $3F and the score)
SCORES = 0x00AC54
SCORE_COUNT = 10
SCORE = 8
# the boot's texts (the routines return by A6: no stack yet), a word, the place in the layers less $600000, and a word,
# the attribute, before every segment (001870 "lea $600000.l, A4", 001876 "adda.w (A5)+, A4", 001878 "move.w (A5)+,
# D5"): passed in A5 to 001870, or a table of them to 001864 (00186C "movea.l (A5,D4.w), A5")
BOOT_TEXT = 3
BOOT_TEXTS = 0x001870
BOOT_TEXT_TABLES = 0x001864
# ---- 013024's step lists ----
# a long by the object's list number, signed (012FFE "lea $1b826.l, A6", 013004 "move.w ($22,A0), D7", 01300A
# "movea.l (A6,D7.w), A6"): entries -36 to 34, entry 0 none. A list is a long, the base of its steps' records in the
# pool (01301E "movea.l (A6), A2"), and words by the object's signed +71, each a record's offset from it or FFFF none
# (013016 "move.w ($4,A6,D7.w), D7", 01301C "bmi $13030"). The lists of a base lie right before it, back to back, and
# a list no entry names starts with the base's long among them (01B9F2, 01BA20)
STEP_LISTS = 0x01B826
STEP_LISTS_BELOW = 36
STEP_LISTS_ABOVE = 35
# a record the lists name: a handler (013022 "movea.l (A2)+, A6", 013024 "jsr (A6)") and what it reads from A2 after
# it, as far as the shortest the handler's records are apart (no other handler reads past it in the scenarios) or
# STEP_ARGUMENTS, and never past the next record a list names: 029166 reads 6 bytes (029174-029184), the last 2 the
# next record's at 01B24E; 02306C (023074 "move.b ($2a,A0), D7") and 025DE6 read none, and their one record each
# is followed by records no list names
STEP = 4
STEP_ARGUMENTS = {0x029166: 6, 0x02306C: 0, 0x025DE6: 0}
# ---- small tables (the last of the read data) ----
# tables the code indexes by a value it bounds, each whole: (first, bytes, kind)
SMALL_TABLES = (
    # 002F86 "lea $3012.l, A6", 002F8C "lea $3042.l, A5", a word each by $104006, below 24 (003000 "cmpi.b #$18,
    # $104006.l"): the title's scale, an index of 0134C0's table (002FD4 "lea $134c0.l, A6")
    (0x003012, 48, "scale steps"), (0x003042, 48, "scale steps"),
    # 04153E "lea $41348.l, A6" by ($35,A0) (04156A "andi.b #$1f, ($35,A0)"), an index of 0134C0's table, and the
    # same from one of three by ($30,A0) (0412F2 "lea $4133c.l, A6", 041300 "movea.l (A6,D6.w), A6", 04130C "move.b
    # (A6,D6.w), D7")
    (0x04133C, 12, "scale step table"), (0x041348, 96, "scale steps"),
    # 0238BE "lea $238d2.l, A1" by ($2a,A0) (0238BA "andi.w #$f, D0"): an object's scale at +F, $20 its whole size
    # (0132B0 "move.b ($f,A4), D6", 0132B4 "muls.w D6, D7", 0132B6 "lsr.l #5, D7")
    (0x0238D2, 16, "scale steps"),
    # the two after them, 22 21, which the mask never reaches (the code at 0238E4 follows)
    (0x0238E2, 2, "unused scale steps"),
    # a long, two animations, the second taken by bit 1 of +27 (05553C "swap D0", 05554C "move.w D0, (A3)"): 8 by
    # ($25,A0) (054482 "lea $55b30.l, A1") and 5 by it less 2 (054808 "lea $55b50.l, A1")
    (0x055B30, 32, "animation pairs"), (0x055B50, 20, "animation pairs"),
    # RAM addresses: 4 by the player (004726 "lea $4834.l, A6", 004732 "movea.l (A6,D7.w), A6"), 5 by ($12,A4)
    # (014696 "lea $146ac.l, A6", 0146A4 "movea.l (A6,D7.w), A6"), 4 by a bit (01E8EC "lea $1e910.l, A1", 01E8F4
    # "movea.l (A1,D7.w), A1")
    (0x004834, 16, "RAM addresses"), (0x0146AC, 20, "RAM addresses"), (0x01E910, 16, "RAM addresses"),
    # a vector's angle, 16 x 16 bytes by its sides over 16 (0147D0 "lea $147fa.l, A6", 0147E8 "lsl.w #4, D6", 0147F0
    # "move.b (A6,D7.w), D7")
    (0x0147FA, 256, "angle table"),
    # bytes by the area, $104300 (005BBA "cmpi.b #$8, $104300.l"): 004CCC "lea $4cf4.l, A6", FF none (004CDE "bmi
    # $4cf2"), else an entry of SPRITE_LISTS' table at 004CFC; 012F16 "lea $12fbc.l, A6", 012F24 "tst.b (A6,D7.w)"
    (0x004CF4, 8, "area bytes"), (0x012FBC, 8, "area bytes"),
    # an object's first values (044A1A "lea $44a2e.l, A6", 044A20 "move.w (A6)+, ($2,A0)", 044A24 "move.w (A6)+,
    # ($60,A0)", 044A28 "move.b (A6)+, ($6e,A0)")
    (0x044A2E, 5, "start values"),
    # a word each to add to an object's x and y: 4 and 4 by ($ff,A1) (059F8C "lea $59fb2.l, A3", 059F9A "lea $59fc2.l,
    # A3", 059FA0 "add.w (A3,D2.w), D0"), 4 by ($ec,A0) less $15 (055ED2 "lea $55f14.l, A1", 055EDC "move.w (A1)+,
    # D2"), 6 (05059A "lea $505ca.l, A2") and 11 (050592 "lea $505e2.l, A2"; 050574 "lea $505ee.l, A2", the last 8 of
    # them) by ($ec,A0) (0505A6 "move.w (A2)+, D0")
    (0x059FB2, 32, "offset pairs"), (0x055F14, 16, "offset pairs"), (0x0505CA, 68, "offset pairs"),
    # 16 bits by ($74,A0) over 16, a bit by the rest (01E51C "lea $1e57a.l, A6", 01E52C "move.w (A6,D6.w), D6", 01E534
    # "btst D7, D6"; 048964 "lea $489b2.l, A6")
    (0x01E57A, 8, "bit masks"), (0x0489B2, 8, "bit masks"),
    # the boot's test compares a byte with each of six (0195F0 "lea $1dc6.l, A6", 0195F6 "move.b (A6), D3", 019690
    # "lea $1dcb.l, A6")
    (0x001DC6, 6, "test values"),
    # the RAM test's bits, 4 bytes for each of 4 areas, one a byte that fails (00189C "lea $1cc4.l, A2", 0018B6 "lea
    # $1cc8.l, A2", 001916 "lea $1ccc.l, A2", 001930 "lea $1cd0.l, A2"; 001A8E "or.b (A2,D5.w), D7"), and the 8 bytes
    # before them, after the checksums, that nothing reads (00 A0 63 80, then 80s)
    (0x001CC4, 16, "RAM test bits"), (0x001CBC, 8, "unused test data"),
    # 8 pairs of words like the offsets of 0593CE's records, which no code names, between 0681DE's records and the
    # child script at 0682CE (056E7A "lea $682ce.l, A6")
    (0x0682AE, 32, "unused offset pairs"),
    # a sound by the player, which 00B18C queues for 00B1D0 to write to the sound CPU (054ABA "lea $54aca.l, A6",
    # 054AC0 "move.w (A6,D7.w), D7", 054AC4 "jmp $b18c.l"; 00B1F4 "move.b D7, $5c0601.l")
    (0x054ACA, 8, "player sounds"),
    # a word by the area, its bit 3 a flag (04F5F8 "lea $6796e.l, A3", 04F5FE "move.w (A3,D5.w), D5", 04F624 "andi.w
    # #$8, D5")
    (0x06796E, 16, "area words"),
)
# the players' offsets 0593CE reads (05929E "lea $67aa6.l, A2", 0592AC "lea $67d36.l, A2", 0592B4 "lea $67fc6.l,
# A2", 0592EC "lea $68096.l, A2"; PLAYER_HALF further by bit 3 of +23, 0593CA "adda.w #$148, A2"): a long by the
# player (0593D6 "movea.l (A2,D3.w), A2"), the address of 6-byte records by ($cc,A0) (0593BE "mulu.w #$6, D2"): a word,
# a word and a byte (0593DA-0593E2) and a pad byte. 067FC6 + PLAYER_HALF falls in 068096's records: no table there
PLAYER_OFFSETS = 0x0593D6
PLAYER_HALF = 0x148
PLAYER_OFFSET = 6
OFFSET_PLAYERS = 4
# the sprite lists 0034A6 copies to the sprites from A4 (0034A0 "lea $180000.l, A4"): a word of records (0034A6
# "move.w (A6)+, D6"), 14 bytes each: a byte, one skipped (0034AE "lea ($1,A6), A6") and 6 words (0034B2-0034C6); A6 a
# list, or an entry of 004CFC's table by an area byte (004CE0 "lea $4cfc.l, A6")
SPRITE_LISTS = 0x0034A6
SPRITE_LIST_RECORD = 14
MAX_SPRITE_LIST = 64
# the words 002684 queues (00266C "move.w D7, (A6)+") from A5, up to FFFF (002686 "cmpi.w #-$1, D7"), included
QUEUED_WORDS = 0x002684
MAX_QUEUED_WORDS = 0x100
# the checksum test from A4 (00195E "lea $1c8c.l, A4"), four times (00196A "bra $1c30" ... 00198E): a long, the first
# byte, a word of 4 KB blocks of every other byte (001C3A "move.w #$fff, D4"), a long, the checksum's address
# (001C54 "movea.l (A4)+, A5", 001C5A "cmp.w (A5), D6")
CHECKSUMS = 0x001C8C
CHECKSUM_COUNT = 4
CHECKSUM_AREA = 10
# boxes of 4 words the code reads from a register: (reader, register). 014452's two corners (014456 "cmp.w (A6), D7"
# ... 01446A "cmp.w ($6,A6), D7"), 01E9DC's and 01CB14's offsets and size (01E9DC "move.w (A6)+, D0" ... 01E9E2), and
# 0459B0's, 0471E8's and 0490EC's
BOXES = ((0x014452, "A6"), (0x01E9DC, "A6"), (0x01CB14, "A6"), (0x0459B0, "A6"), (0x0471E8, "A6"), (0x0490EC, "A6"))
BOX = 8
# the rank, 0 to 15 (011D84 "move.b D0, $104310.l"), and what it picks: the part records' (PART_RECORD_TABLES) fields
# at +4 to +24 are addresses of RANK_FIELDS (013858-0139AC from ($48,A4), 4 bytes into the record: 0138A6 "movea.l
# ($0,A5), A6", 0138B4 "move.b (A6,D7.w), ($37,A4)" by the rank times 2, 0138C0 by the rank, 0138F2 and 0138FA words,
# 013920 "move.b (A6,D6.w), D2" pairs by 16 directions), and at +24 a list for 013A76: a count (013A80 "move.b (A6)+,
# D4") and 6 bytes each (013A90-013ABA)
PART_RECORD_TABLES = ("rider_motion_records", "outlaw_motion_records")
RANK = 16
RANK_FIELDS = ((4, 2 * RANK, "rank pairs"), (8, RANK, "rank bytes"), (12, 2 * RANK, "rank words"),
               (16, 2 * RANK, "rank words"), (20, 2 * RANK, "direction offsets"))
RANK_SPRITES = 24
PART_SPRITE = 6
# rank pairs the code reads from A6 (0475DA "lea $1595c.l, A6", 0475EA "move.b (A6,D7.w), ($74,A0)"; 047922, 047BE8),
# and the ones a step of the handler RANK_STEP points at (04595E "movea.l (A2)+, A6", 04596A)
RANK_READERS = (0x0475EA, 0x047932, 0x047BF8)
RANK_STEP = 0x045958
# 011D1A-011D84: a base by the setting (011D1A "lea $11d8c.l, A6", 011D28 "move.b (A6,D7.w), D0"), and 9 longs by the
# players (011D2C "lea $11d94.l, A6", 011D50 "cmpi.b #$8, D7", 011D5C "movea.l (A6,D7.w), A6"), each 16 bytes to add
RANK_BASES = 0x011D8C
RANK_BASE_COUNT = 8
RANK_STEP_TABLE = 0x011D94
RANK_STEP_COUNT = 9
RANK_STEPS = 16
# 05C152's sequences from A6 (05C16A "lea (A6,D0.w), A6"): a word, the frames (05C16E "move.w (A6)+, D0"), and a long, a
# handler (05C17C "movea.l (A6)+, A6"), up to a word FFFF (05C170 "cmpi.w #-$1, D0"), included
SEQUENCES = 0x05C16A
SEQUENCE_STEP = 6
MAX_SEQUENCE = 0x100
ENGINE_READERS = (range(0x013032, 0x01345E), range(0x013652, 0x013792), range(0x013818, 0x013850),
                  range(0x013CDC, 0x013D4C), range(0x023D3C, 0x023D54),
                  range(0x00C506, 0x00C52C), range(0x00C52E, 0x00C616),     # (not 00C52C, its commands' table)
                  range(0x05A640, 0x05A6BE), range(0x00C370, 0x00C376), range(0x00C3DC, 0x00C506),
                  range(0x00C75C, 0x00C862), range(0x05C11C, 0x05C14A),
                  range(0x04DBAA, 0x04DCD8), range(0x04DF64, 0x04DFD8), range(0x04E110, 0x04E180),
                  range(0x04EE70, 0x04F220), range(0x04F3C2, 0x04F462), range(0x05A0E6, 0x05A112),
                  range(0x05A174, 0x05A184), range(0x05CB96, 0x05CC06),
                  range(0x00CFC2, 0x00D000), range(0x00D008, 0x00D046), range(0x00D04E, 0x00D0C2),
                  range(0x05BED0, 0x05BEF0), range(0x00CCA0, 0x00CD3E), range(0x05C292, 0x05C328), range(0x00CDC4, 0x00CE52),
                  range(0x00CE6A, 0x00CFC0), range(0x055326, 0x055338), range(0x05535C, 0x055368),
                  range(0x055554, 0x0556A2), range(0x05526E, 0x055276), range(0x058B2E, 0x058B94),
                  range(0x05BF08, 0x05BF1A), range(0x05BFBC, 0x05C028),
                  range(0x008CF4, 0x008D5A), range(0x00863A, 0x008682), range(0x008FF4, 0x0090E4),
                  range(0x009340, 0x0093F6), range(0x00AE1A, 0x00AE2E),
                  range(0x012780, 0x0127C0), range(0x01283E, 0x012908), range(0x012922, 0x012AE8),
                  range(0x012B68, 0x012E70), range(0x013D4E, 0x013FB4), range(0x014912, 0x01492E),
                  range(0x0145BA, 0x0145CC), range(0x00316E, 0x003210), range(0x0064B6, 0x006570),
                  range(0x008A06, 0x008A26), range(0x00AC1C, 0x00AC46), range(0x001864, 0x001898),
                  range(0x012FFE, 0x013022))


class Walk:
    """What the walk found: spans {first: (stop, kind)}, and the problems it ran into"""

    def __init__(self, analysis):
        self.analysis = analysis
        self.mem = analysis.mem
        self.spans = {}
        self.owner = {}             # every byte walked -> where its span starts
        self.problems = []
        self._starts = None         # the analysis's block starts, sorted (state_at)
        self.bases = {}             # {base: the instruction that stores it, or the table it is an entry of}
        self.tables = {}            # {base: [animation addresses]}
        self.parts = {}             # {base: the most parts an animation of it has}
        self.streams = {}           # {start: (stop, poses, animations, jumps, handlers)}, None for none
        self.pose_tables = defaultdict(set)     # {pose table: the poses the streams show}
        self.poses = set()
        self.arrays = {}            # {pose array: the most bytes a pose's count lets it have}
        self.pose_table_ends = []   # where the pose tables end (walk_object_links)
        self.leftovers = []         # (first, stop, family) of the unused bytes between a family's data (walk_leftovers)
        self.unreached = []         # the RLE maps no walked source reaches (unreached_maps)
        self.unreached_palette_data = []    # (first, kind) of the palette records and fades no code passes
        self.pointed = set()        # the places the code names and the walk starts (walk_pose_arrays)
        # the places symbols.txt names that the walk starts from
        names = {symbol.name: address for address, symbol in analysis.symbols.items()}
        missing = [name for name in NAMES if name not in names]
        if missing:
            raise SystemExit("data_walk: symbols.txt names no " + ", ".join(missing))
        self.places = {name: names[name] for name in NAMES}
        self.part_records = {}      # {address: records}
        self.stops = set()          # where a stream that holds its part ends (read_stream)
        self.unknown_handlers = defaultdict(set)    # {handler a stream names that HANDLERS lacks: the streams}
        self.choice_tables = set()  # the tables CHOICE_HANDLER goes on from (not walked: the index is the object's)
        self.object_scripts = {}    # {an object's script: the highest frame it and the ones it goes on from show}
        self.unreached_objects = []     # the lists of objects no code passes (unreached_object_lists)
        self.frame_tables = {}      # {a table of frames: the highest frame its lists show}
        self.no_texts = []          # (table, entry's number, address, why) of the entries of texts' tables no text
        self.text_forms = defaultdict(set)  # {a text's start: the forms of its first segment it is read with}
        self.slots = 0              # the records of OBJECT_SLOTS (walk_spawns)
        self.script_starts = set()  # where the code and the pool start child scripts (walk_spawns)
        self.script_sources = defaultdict(set)      # {a start: the calls and the pool's records that pass it}
        self.code_reads = {}        # {first byte of code read as data: (stop, what reads it, where it is read from)}
        self.named = set()          # the places the code names (walk_spawns)
        self.unreached_word_maps = []   # the word maps no code passes (walk_word_maps)
        self.unreached_step_lists = []  # the step lists no entry of STEP_LISTS names (walk_step_lists)
        self.unreached_sprite_lists = []    # the sprite lists no code passes (walk_sprite_lists)
        self.unreached_queued_words = []    # the lists of queued words no code passes (walk_queued_words)

    def in_program(self, address):
        return m68000_analysis.CODE_START <= address < m68000_analysis.CODE_END

    def long(self, address):
        return self.mem.r32(address) & 0xFFFFFF

    def code(self, first, stop):
        return any(address in self.analysis.owner for address in range(first, stop))

    def claim(self, first, stop, kind):
        """The bytes first..stop are a 'kind'; False if they are code or something else already"""
        for address in range(first, stop):
            if address in self.analysis.owner:
                self.problems.append(f"{kind} at {first:06X} runs into code at {address:06X}")
                return False
        here = self.spans.get(first)
        if here == (stop, kind):
            return True
        taken = {self.owner[address] for address in range(first, stop) if address in self.owner}
        if here is not None:
            taken.add(first)
        if taken and all(self.spans[start][1] == kind for start in taken):
            # two of a kind that share bytes (an array a pose reads fewer entries of, a stream another jumps into): one span
            first = min([first] + list(taken))
            stop = max([stop] + [self.spans[start][0] for start in taken])
            for start in taken:
                del self.spans[start]
            self.spans[first] = (stop, kind)
            for address in range(first, stop):
                self.owner[address] = first
            return True
        if taken:
            other = here if here is not None else (self.spans[min(taken)][0], self.spans[min(taken)][1])
            start = first if here is not None else min(taken)
            self.problems.append(f"{kind} at {first:06X}-{stop - 1:06X} runs over a {other[1]} at "
                                 f"{start:06X}-{other[0] - 1:06X}")
            return False
        self.spans[first] = (stop, kind)
        for address in range(first, stop):
            self.owner[address] = first
        return True

    def arguments(self, target, registers):
        """For every call or jump to 'target': {register: the immediate it was set to} from the instructions
        just before it (lea, movea.l #, moveq, move #), within the same run of code (TMNT's)"""
        found = []
        ordered = sorted(self.analysis.instructions)
        for number, address in enumerate(ordered):
            instruction = self.analysis.instructions[address]
            if instruction.target != target or instruction.flow not in (m68000_analysis.dis.FLOW_CALL,
                                                                        m68000_analysis.dis.FLOW_JUMP):
                continue
            values = {}
            for back in ordered[max(0, number - SEARCH_BACK):number][::-1]:
                before = self.analysis.instructions[back]
                operands = before.operands
                if before.flow != m68000_analysis.dis.FLOW_NORMAL or back + before.length not in self.analysis.instructions:
                    break
                if len(operands) == 2 and operands[1].mode in ("areg", "dreg") and operands[1].reg in registers \
                        and operands[1].reg not in values:
                    source = operands[0]
                    if before.mnemonic in ("lea", "movea", "move", "moveq") and source.mode in \
                            ("immediate", "quick", "abs_long", "abs_short", "pc_disp") and \
                            (before.mnemonic == "lea" or source.mode in ("immediate", "quick")):
                        values[operands[1].reg] = source.value & 0xFFFFFF
                    else:
                        values[operands[1].reg] = None
            found.append((address, values))
        return found

    def state_at(self, address):
        """What the analysis says the address registers hold just before the instruction at 'address'"""
        if self._starts is None:
            self._starts = sorted(self.analysis.entry_states)
        start = self._starts[bisect_right(self._starts, address) - 1]
        state = dict(self.analysis.entry_states[start])
        while start < address:
            instruction = self.analysis.instructions[start]
            if instruction.flow == m68000_analysis.dis.FLOW_CALL:
                kept = self.analysis.preserved.get(instruction.target, ())
                state = {register: values for register, values in state.items() if register in kept}
            elif instruction.flow == m68000_analysis.dis.FLOW_NORMAL:
                self.analysis.step(instruction, state)
            start += instruction.length
        return state

    def held(self, address, register):
        """The values the analysis says 'register' holds just before the instruction at 'address'"""
        return m68000_analysis.known(self.state_at(address).get(register))

    # ---- reading without walking: is it one? ----

    def is_base(self, base):
        """The long before 'base' holds a pose table's address, and its first animation is in the program"""
        return base % 2 == 0 and self.in_program(base - 4) and self.in_program(self.long(base - 4)) \
            and not self.code(base - 4, base + 4) and self.in_program(self.long(base))

    def stream(self, start):
        """Read the stream at 'start': (stop, poses, animations, jumps, handlers), or None if it is none"""
        if start in self.streams:
            return self.streams[start]
        self.streams[start] = None      # (a stream that jumps back to itself)
        found = None
        if start % 2 == 0 and self.in_program(start):
            found = self.read_stream(start)
        self.streams[start] = found
        return found

    def read_stream(self, start):
        at, poses, animations, jumps, handlers = start, set(), set(), [], set()
        while at - start < MAX_STREAM:
            if self.code(at, at + 2):
                return None
            delay, command = self.mem.r8(at), self.mem.r8(at + 1)
            at += 2
            if delay:
                poses.add(command)
                continue
            if command & 0x08:
                animations.add(self.mem.r16(at) & 0xFF)
                return at + 2, poses, animations, jumps, handlers
            if command & 0x10:
                low = self.mem.r8(at + 1)
                at += 6 + (2 if low & 0x80 else 0) + (2 if low & 0x40 else 0) + (2 if low & 0xC0 else 0)
            if command & 0x20:
                handler = self.long(at)
                if handler == CHOICE_HANDLER:
                    self.choice_tables.add(self.long(at + 4))
                    return at + 8, poses, animations, jumps, handlers
                if handler not in HANDLERS and handler not in HANDLERS_WITHOUT_ARGUMENTS:
                    self.unknown_handlers[handler].add(start)
                    return None
                handlers.add((handler, self.mem.r16(at + 4) if handler in HANDLERS else None))
                at += 4 + HANDLERS.get(handler, 0)
            if command & 0x40:
                target = self.long(at)
                if target % 2 or not self.in_program(target):
                    return None
                jumps.append(target)
                return at + 4, poses, animations, jumps, handlers
            delay, pose = self.mem.r8(at), self.mem.r8(at + 1)
            at += 2
            poses.add(pose)
            if not delay or (command & 0x80 and at in self.stops):
                return at, poses, animations, jumps, handlers
        return None

    def animation(self, address, stops):
        """The entries of the animation at 'address' before the first of 'stops', the first stream it points
        at, anything walked or code: [(entry, stream or None)], or None if the first is no stream"""
        entries, at, first_stream = [], address, None
        while len(entries) < MAX_PARTS:
            if at in stops or at in self.owner or self.code(at, at + 2) or (first_stream is not None and at >= first_stream):
                break
            if self.mem.r16(at) & 0x8000:
                entries.append((at, None))
                at += 2
                continue
            stream = self.long(at)
            if self.code(at, at + 4) or self.stream(stream) is None:
                if not entries:
                    return None
                break
            entries.append((at, stream))
            if stream > address:
                first_stream = stream if first_stream is None else min(first_stream, stream)
            at += 4
        return entries

    # ---- walking ----

    def find_bases(self):
        """The bases the code stores at an object's +4C: constants, and the entries of the tables it reads them from"""
        for address in sorted(self.analysis.instructions):
            instruction = self.analysis.instructions[address]
            operands = instruction.operands
            if instruction.mnemonic != "move" or instruction.size != "l" or len(operands) != 2 \
                    or operands[1].mode != "disp" or operands[1].disp != BASE_FIELD:
                continue
            source = operands[0]
            if source.mode == "immediate":
                if self.is_base(source.value & 0xFFFFFF):
                    self.bases.setdefault(source.value & 0xFFFFFF, f"{address:06X}")
                elif source.value:
                    self.problems.append(f"{address:06X} stores {source.value & 0xFFFFFF:06X} at +4C, which is no animation base")
            elif source.mode == "disp" and source.disp == BASE_FIELD:
                continue        # (one object's base copied to another)
            elif source.mode == "postinc" and address in BASE_READS + OTHER_BASES:
                continue        # (BASE_RECORDS, OTHER_BASES)
            elif source.mode in ("index", "postinc"):
                held = self.held(address, source.reg)
                tables = sorted(value for kind, value in held if kind == m68000_analysis.CONSTANT)
                if not tables:
                    self.problems.append(f"{address:06X} stores a base from {source.text}, which holds {sorted(held)}")
                for table in tables:
                    entry = table
                    while entry - table < 4 * MAX_ANIMATIONS and self.is_base(self.long(entry)):
                        self.bases.setdefault(self.long(entry), f"{address:06X} from {table:06X}")
                        entry += 4
                    if entry == table:
                        self.problems.append(f"{address:06X} stores a base from {table:06X}, which holds none")
                    elif source.mode == "index":
                        self.claim(table, entry, "animation bases")
            else:
                self.problems.append(f"{address:06X} stores a base from {source.text}")
        for table, count, size, offset in BASE_RECORDS:
            self.claim(table, table + 4 * count, "base records")
            for index in range(count):
                record = self.long(table + 4 * index)
                self.claim(record, record + size, "base records")
                if self.is_base(self.long(record + offset)):
                    self.bases.setdefault(self.long(record + offset), f"record {record:06X}")
                else:
                    self.problems.append(f"base record {record:06X} holds no base at +{offset}")

    def walk_animations(self):
        self.find_bases()
        pose_tables = {self.long(base - 4) for base in self.bases}
        stops = {base - 4 for base in self.bases} | pose_tables
        candidates = {}
        for base in sorted(self.bases):
            entries, at = [], base
            while len(entries) < MAX_ANIMATIONS and (at == base or at not in stops) and not self.code(at, at + 4):
                address = self.long(at)
                if not self.in_program(address) or address % 2 or (entries and at >= min(e for e in entries if e > base)
                                                                   if any(e > base for e in entries) else False):
                    break
                entries.append(address)
                at += 4
            candidates[base] = entries
        starts = stops | {address for entries in candidates.values() for address in entries} \
            | {base + 4 * index for base, entries in candidates.items() for index in range(len(entries))}
        # where a held stream stops: those, the pose tables, and every long the animations may hold (the streams
        # they point at)
        self.stops = set(starts)
        for address in {address for entries in candidates.values() for address in entries}:
            at, first_stream = address, None
            while at - address < 4 * MAX_PARTS and self.in_program(at) and (first_stream is None or at < first_stream):
                if self.mem.r16(at) & 0x8000:
                    at += 2
                    continue
                stream = self.long(at)
                if stream % 2 or not self.in_program(stream):
                    break
                self.stops.add(stream)
                if stream > address:
                    first_stream = stream if first_stream is None else min(first_stream, stream)
                at += 4
        # an animation's entries stop at the first stream it points at, a table or code, not at another animation:
        # they share tails (one starts 4 bytes into another)
        tables = stops | {base + 4 * index for base, entries in candidates.items() for index in range(len(entries))}
        reads = {}
        for base, entries in candidates.items():
            counts, table = [], []
            for address in entries:
                if address in pose_tables:
                    table.append(address)       # (a placeholder: 0312D2's 5, 6 and 8 hold its pose table)
                    continue
                read = self.animation(address, tables)
                if read is None:
                    break
                table.append(address)
                counts.append(len(read))
                reads[address] = read
            if not table:
                self.problems.append(f"base {base:06X} ({self.bases[base]}): its first animation {entries[0]:06X} is none"
                                     if entries else f"base {base:06X} ({self.bases[base]}): no animations")
                continue
            while table and table[-1] in pose_tables:
                table.pop()
            if not counts:
                self.problems.append(f"base {base:06X} ({self.bases[base]}): its table holds only its pose table")
                continue
            self.tables[base] = table
            self.parts[base] = max(counts)
        for base, table in self.tables.items():
            self.claim(base - 4, base + 4 * len(table), "animation table")
            poses, second = self.long(base - 4), False
            for address in table:
                if address in pose_tables:
                    continue
                read = reads[address]
                stop = read[-1][0] + (2 if read[-1][1] is None else 4)
                self.claim(address, stop, "animation")
                for _, stream in read:
                    if stream is not None:
                        second |= self.walk_stream(stream, base, poses)
            if second:
                self.claim(base - 8, base - 4, "animation table")
                self.walk_stream_poses(base, self.long(base - 8))
        for table, poses in sorted(self.pose_tables.items()):
            self.walk_pose_table(table, poses)
        self.walk_pose_arrays()
        self.walk_object_links()

    def walk_stream(self, start, base, poses):
        """Walk the stream at 'start' and the ones it goes on to; True if one of them asks for the second poses"""
        second, todo, seen = False, [start], set()
        while todo:
            at = todo.pop()
            if at in seen:
                continue
            seen.add(at)
            read = self.stream(at)
            if read is None:
                self.problems.append(f"base {base:06X}: the stream at {at:06X} is none")
                continue
            stop, shown, animations, jumps, handlers = read
            self.claim(at, stop, "animation stream")
            self.pose_tables[poses] |= shown
            self.stream_poses.setdefault(base, set()).update(shown)
            for animation in animations:
                if animation >= len(self.tables.get(base, ())):
                    self.problems.append(f"base {base:06X}: the stream at {at:06X} starts animation {animation}, "
                                         f"past its table's {len(self.tables.get(base, ()))}")
            second |= any(handler == SECOND_POSES and word & SECOND_POSES_BIT for handler, word in handlers)
            todo.extend(jumps)
        return second

    def walk_stream_poses(self, base, table):
        if not self.in_program(table):
            self.problems.append(f"base {base:06X}: its second pose table {table:06X} is not in the program")
            return
        self.pose_tables[table] |= self.stream_poses.get(base, set())

    def walk_pose_table(self, table, poses):
        if not poses:
            return
        # as far as the highest pose a stream shows, but no further than the poses it points at, anything walked,
        # or a long that is no pose's address (03E2C4's 140 addresses, then the poses at 03E4F4, which stream
        # 03E174 of an animation no scenario plays would read as its 157th); then on over the poses no stream
        # shows, as far as the same things (035802's last 8, the inline poses at 036874)
        pointed, count = set(), 0
        while True:
            at, pose = table + 4 * count, self.mem.r32(table + 4 * count)
            if (count and at in self.owner) or at in pointed or pose >> 24 or not self.in_program(pose) \
                    or self.code(pose, pose + 2) or (pose in self.owner and pose not in self.poses):
                break
            pointed.add(pose)
            count += 1
        if count <= max(poses):
            self.problems.append(f"pose table {table:06X} has {count} poses, its streams show up to {max(poses)}: "
                                 + " ".join(str(pose) for pose in sorted(poses) if pose >= count))
        if not count or not self.claim(table, table + 4 * count, "pose table"):
            return
        self.pose_table_ends.append(table + 4 * count)
        for number in range(count):
            self.walk_pose(self.long(table + 4 * number), table, number)

    def walk_object_links(self):
        """The long some pose tables end with, the address of the next object's base less 4 (0306A6: 0309C8, the
        base at 0309CC; 0380C0: 038206, 03820A's), which no code reads"""
        for end in self.pose_table_ends:
            while end not in self.owner and self.mem.r32(end) + 4 in self.bases:     # (04314E's: three, to 043428)
                self.claim(end, end + 4, "object link")
                end += 4

    def walk_pose(self, pose, table, number):
        if pose in self.poses:
            return
        self.poses.add(pose)
        if not self.in_program(pose):
            self.problems.append(f"pose table {table:06X}: pose {number} at {pose:06X} is not in the program")
            return
        count = self.mem.r8(pose)
        if count & 0x80:
            count = -count & 0xFF
            self.claim(pose, pose + 2 + count * sum(POSE_INLINE), "pose")
            return
        if not self.claim(pose, pose + 2 + 4 * len(POSE_ENTRY), "pose"):
            return
        entries = self.directions(count)
        for index, size in enumerate(POSE_ENTRY):
            array = self.long(pose + 2 + 4 * index)
            if not self.in_program(array):
                self.problems.append(f"pose {pose:06X}: its array {index} at {array:06X} is not in the program")
                continue
            self.arrays[array] = max(self.arrays.get(array, 0), size * entries)

    def walk_pose_arrays(self):
        """The poses' arrays, as far as the next one or anything else walked: a part turns through fewer
        directions than its pose's count allows (02FDFC's count is 16, its arrays of bytes 7 apart), and the
        data is packed. Where the next thing walked is further than what the poses read, the bytes up to it
        are the array's entries no pose reads (040FA2's poses read 2 of its quads, and 14 more like them follow),
        as far as the most an array has (DIRECTIONS_MOST entries) and no further than a place the code names"""
        starts = sorted(set(self.arrays) | set(self.spans))
        # the places the code names (an absolute, PC-relative or immediate operand), and the starts of what is walked
        pointed = {operand.value & 0xFFFFFF for instruction in self.analysis.instructions.values()
                   for operand in instruction.operands if operand.mode in ("abs_long", "abs_short", "pc_disp", "immediate")}
        pointed |= set(starts) | self.poses
        element = {}
        for pose in self.poses:
            if self.in_program(pose) and not self.mem.r8(pose) & 0x80:
                for index, size in enumerate(POSE_ENTRY):
                    array = self.long(pose + 2 + 4 * index)
                    element[array] = max(element.get(array, 1), size)
        for array, size in sorted(self.arrays.items()):
            following = starts[bisect_right(starts, array):]
            limit = following[0] if following else array + size
            stop = min(array + size, limit)
            self.claim(array, stop, "pose array")
            most = array + DIRECTIONS_MOST * element.get(array, 1)
            tail = stop
            while tail < limit and tail not in self.owner and not self.code(tail, tail + 1) \
                    and (tail == stop or tail not in pointed):
                tail += 1
                if tail > most:
                    break
            if stop < tail <= most:
                self.claim(stop, tail, "pose array")
        self.pointed = pointed

    def unreached_maps(self):
        """The RLE maps no walked source reaches: after a map and the zeros that end it, an RLE map that ends exactly
        where the next thing walked starts, or at the zeros before it (0A5F80, between the maps at 0A59F0 and
        0A60DA)"""
        found = True
        while found:
            found = False
            starts = sorted(self.spans)
            for before, after in zip(starts, starts[1:]):
                stop, kind = self.spans[before]
                if kind != "tile map":
                    continue
                for first in range(stop + (stop & 1), min(stop + 6, after), 2):
                    if any(self.mem.r8(at) for at in range(stop, first)) or self.code(first, after):
                        break
                    end = self.rle_stop(first, quiet=True)
                    if end is not None and end <= after and not any(self.mem.r8(at) for at in range(end, after)):
                        self.unreached.append(first)
                        found |= self.claim(first, end, "tile map")
                        break

    def walk_leftovers(self):
        """The bytes between two things of a family's data walked (LEFTOVER_FAMILIES) that nothing walked or the
        code names, no more than LEFTOVER of them (040C32's 80, after the bytes of 040C22 the poses read: no pose
        and no code reads them; the tiles after the highest a picture uses; the cells of a map with a stride no
        picture draws), and the zeros after an RLE map up to data symbols.txt names (the end command a map that
        ends with its last cell never reads, and the padding)"""
        # (not a mask's immediate: 0501A6 "andi.w #$dfff, ($36,A0)" names no 00DFFF)
        pointed = {operand.value & 0xFFFFFF for instruction in self.analysis.instructions.values()
                   for operand in instruction.operands if operand.mode in ("abs_long", "abs_short", "pc_disp", "immediate")
                   and not (operand.mode == "immediate" and instruction.mnemonic in MASKS)}
        named = set(self.analysis.symbols)
        family = {kind: name for name, kinds in LEFTOVER_FAMILIES.items() for kind in kinds}
        starts = sorted(set(self.spans) | named)
        for before, after in zip(starts, starts[1:]):
            if before not in self.spans or self.spans[before][1] not in family:
                continue
            stop, kind = self.spans[before]
            colours = family[kind] == "palette" and 0 < after - stop <= UNUSED_PALETTES * PALETTE and \
                not (after - stop) % PALETTE and not any(self.mem.r16(at) & 0x8000 for at in range(stop, after, 2))
            if not (0 < after - stop <= LEFTOVER or colours) or self.code(stop, after) or \
                    any(at in pointed for at in range(stop, after)):
                continue
            next_kind = self.spans[after][1] if after in self.spans else None
            zeros = kind == "tile map" and not any(self.mem.r8(at) for at in range(stop, after))
            if family.get(next_kind) == family[kind] or zeros:
                self.leftovers.append((stop, after, family[kind]))
        # and after a map that nothing walked follows, its 0 command and the padding to an even address (0A8CF4,
        # after the last of the second chip; not 0A56A4's 00, where a map no walked source reaches starts)
        listed = {first for first, _, _ in self.leftovers}
        for first, (stop, kind) in list(self.spans.items()):
            zeros = stop
            while kind == "tile map" and zeros < (stop + 2) & ~1 and not self.mem.r8(zeros) and zeros not in self.owner \
                    and zeros not in named:
                zeros += 1
            if zeros > stop and stop not in listed and (zeros in self.owner or zeros in named or self.mem.r8(zeros)):
                self.leftovers.append((stop, zeros, "picture"))
        for first, stop, name in self.leftovers:
            self.claim(first, stop, f"unused {name} data")

    def directions(self, count):
        """The entries a pose of 'count' reads: a direction byte shifted by its DIRECTION_STEPS record"""
        if not count or count >= FIXED[0][1] // 2:
            return 1
        shift = self.mem.r8(DIRECTION_STEPS + 2 * count + 1)
        return (0xFF >> shift) + 1 if shift < 8 else 1

    def walk_part_records(self):
        """What 013CDC reads from A6 where the code calls it, as far as the next thing walked or code"""
        for address in sorted(self.analysis.instructions):
            instruction = self.analysis.instructions[address]
            if instruction.target != PART_RECORDS or instruction.flow not in (m68000_analysis.dis.FLOW_CALL,
                                                                              m68000_analysis.dis.FLOW_JUMP):
                continue
            held = self.held(address, "A6")
            records = sorted(value for kind, value in held if kind == m68000_analysis.CONSTANT)
            if not records:
                self.problems.append(f"{address:06X} calls 013CDC with A6 {sorted(held)}")
            for first in records:
                self.part_records.setdefault(first, address)
        # and what the code sets A6 to just before a call, where the analysis does not see it in (020AF8 "lea $20b20.l,
        # A6" falls into func_020AFE's "jsr $13cdc.l", whose entry the analysis has from its one caller, 020DDE)
        for address, values in self.arguments(PART_RECORDS, ("A6",)):
            if values.get("A6"):
                self.part_records.setdefault(values["A6"], address)
        scripts = {values["A6"] for target in SCRIPTS for _, values in self.arguments(target, ("A6",)) if values.get("A6")}
        starts = sorted(set(self.spans) | set(self.part_records) | scripts)
        for first in sorted(self.part_records):
            following = starts[bisect_right(starts, first):]
            limit = min(following[0] if following else m68000_analysis.CODE_END, first + PART_RECORD * MAX_PARTS)
            stop = first
            while stop + PART_RECORD <= limit and not self.code(stop, stop + PART_RECORD):
                stop += PART_RECORD
            call = self.part_records[first]
            after = self.analysis.instructions.get(call + self.analysis.instructions[call].length)
            words = after is not None and after.flow == m68000_analysis.dis.FLOW_CALL and after.target == DIFFICULTY_WORDS
            if words and stop - first > 2 * DIFFICULTIES:
                stop -= 2 * DIFFICULTIES
                self.claim(stop, stop + 2 * DIFFICULTIES, "difficulty words")
            if stop == first:
                self.problems.append(f"part records at {first:06X} ({call:06X}): none fit")
                continue
            self.claim(first, stop, "part records")

    # ---- pictures ----

    def picture(self, address, header):
        """Walk the picture 05A640 draws from 'address': a tile picture (its 'header' flag, bit 7 of a record's
        +8 or +9) or an RLE map"""
        if address == NO_PICTURE:
            return
        if not self.in_program(address):
            self.problems.append(f"picture at {address:06X}: not in the program")
        elif header:
            self.tile_picture(address)
        else:
            self.rle_map(address)

    def tile_picture(self, header):
        """05A654: the destination and its limit (two longs), the address of the tiles, the columns and rows (a byte
        each), a word added to the indexes' address after each row and the address of the indexes, a byte a tile
        (05A672), whose 32 bytes are at the tiles' address plus 32 times it (05A67C "lsl.w #5, D6", 05A682-05A690)"""
        tiles, columns, rows = self.long(header + 8), self.mem.r8(header + 12) or 256, self.mem.r8(header + 13) or 256
        stride, cells = self.mem.r16(header + 14), self.long(header + 16)
        stride -= 0x10000 if stride & 0x8000 else 0
        if not self.claim(header, header + TILE_HEADER, "picture header"):
            return
        self.walk_tiles(tiles, [cells + row * (columns + stride) for row in range(rows)], columns)

    def walk_tiles(self, tiles, rows, columns):
        """The rows of a picture's tile indexes, a byte each, and the tiles they name, from the first up to the
        highest (the ones between are the set's)"""
        used = set()
        for row in rows:
            if not self.in_program(row) or not self.claim(row, row + columns, "picture indexes"):
                return
            used.update(self.mem.r8(at) for at in range(row, row + columns))
        if not used:
            return
        if not self.in_program(tiles):
            self.problems.append(f"tiles at {tiles:06X}: not in the program")
            return
        self.claim(tiles, tiles + TILE * (max(used) + 1), "tiles")

    def rle_map(self, start):
        """Walk the RLE map at 'start' (rle_stop)"""
        stop = self.rle_stop(start)
        if stop is None:
            return False
        return self.claim(start, stop, "tile map")

    def rle_stop(self, start, quiet=False):
        """00C506: a tile map, packed: its destination (a long), its columns and rows (a byte each), then commands
        by 00C532's table of a byte each: 0 the end; 1 a count and two bytes, the cells all of them; 2 a count and a
        byte a cell (the attribute 4 set); 3 a count and two bytes a cell; 4 the attribute; 5 a first byte and a
        count, the cells counting up from it. The map also ends with its last cell, even inside a run (00C566 "dbra
        D1" falls to the rts), and a count of 0 is 256"""
        columns, rows = (self.mem.r8(start + 4) - 1) & 0xFF, (self.mem.r8(start + 5) - 1) & 0xFF
        at, cells = start + 6, -1          # D1 and D3: the rows and the cells of the row left, as dbra counts them
        while at - start < MAX_MAP:
            command = self.mem.r8(at)
            at += 1
            if command == 0 or command > 5:
                break
            if command == 4:
                at += 1
                continue
            if command in (1, 5):
                count, each = self.mem.r8(at if command == 1 else at + 1), 0
                at += 3 if command == 1 else 2
            else:
                count, each = self.mem.r8(at), command - 1
                at += 1
            count, cells = count or 256, columns if cells < 0 else cells
            while True:
                at += each
                count -= 1
                cells -= 1
                if cells < 0:
                    if not rows:
                        return at
                    rows -= 1
                    if count:
                        cells = columns
                if not count:
                    break
        if command:
            if not quiet:
                self.problems.append(f"tile map at {start:06X}: command {command:02X} at {at - 1:06X}")
            return None
        return at

    def byte_picture(self, header):
        """00C370: the destination and its limit (two longs), the address of the tiles (00C370-00C374), then the
        columns and rows (a byte each: 00C3E0, 00C3E2) and a byte a cell (D3 0: 00C4C8), the tiles'
        indexes, row after row"""
        if not self.claim(header, header + BYTE_PICTURE_HEADER, "picture header"):
            return
        tiles, columns, rows = self.long(header + 8), self.mem.r8(header + 12) or 256, self.mem.r8(header + 13) or 256
        cells = header + BYTE_PICTURE_HEADER
        self.walk_tiles(tiles, [cells + row * columns for row in range(rows)], columns)

    def picture_script(self, start):
        """00C75C, then 00C7BC a step at a time: the address its pictures' offsets are from is the long before
        it (00C762 "movea.l (-$4,A6), A5"); a step is a word, then a word for 00B18C if its bit 13 is set
        (00C784, 00C810), a routine's address if bit 12 (00C826, 00C82E "jsr (A6)"), and the offset of the
        picture 00C370 draws (00C7A4/00C83C "move.w (A6), D7", "lea (A5,D7.w), A6"). Bit 15 ends it (00C7F6;
        in its first step, a jump), bit 14 jumps to the base plus the word after it (00C802-00C808)"""
        base = self.long(start - 4)
        if not self.in_program(base):
            self.problems.append(f"picture script at {start:06X}: its base {base:06X} is not in the program")
            return
        self.claim(start - 4, start, "picture script")
        todo, seen, first = [start], set(), True
        while todo:
            at = todo.pop()
            if at in seen:
                continue
            seen.add(at)
            begin = at
            while at - begin < MAX_SCRIPT:
                word = self.mem.r16(at)
                at += 2
                if word & 0x8000 and not first or word & 0x4000 and not first:
                    if word & 0x4000 and not word & 0x8000:
                        todo.append((base + self.signed16(at)) & 0xFFFFFF)
                        at += 2
                    break
                if word & 0x8000:               # (the first step's jump)
                    todo.append((base + self.signed16(at)) & 0xFFFFFF)
                    at += 2
                    break
                at += (2 if word & 0x2000 else 0) + (4 if word & 0x1000 and not first else 0)
                self.byte_picture((base + self.signed16(at)) & 0xFFFFFF)
                at += 2
                first = False
            self.claim(begin, at, "picture script")

    def scroll_lists(self):
        """The lists of tile pictures drawn as the screen scrolls (SCROLL_LISTS): the code stores where one starts
        (05B734 "move.l #$7039e, $106032.l"); an entry is a scroll position, FFFFFFFF its end (05C11E "move.l (A1)+,
        D1", 05C120 "cmpi.l #-$1, D1"), then a tile picture's header (05C136-05C146, 05C14A "jsr $5a666.l")"""
        for address, entry in self.stores(SCROLL_LISTS):
            if not self.in_program(entry):
                self.problems.append(f"{address:06X} starts a scroll list at {entry:06X}, not in the program")
                continue
            while self.mem.r32(entry) != NO_PICTURE and self.in_program(entry) and not self.code(entry, entry + 4):
                if entry in self.owner:
                    break       # (the rest of a list walked already)
                self.claim(entry, entry + 4, "scroll list")
                self.tile_picture(entry + 4)
                entry += 4 + TILE_HEADER
            if self.mem.r32(entry) == NO_PICTURE:
                self.claim(entry, entry + 4, "scroll list")

    def signed16(self, address):
        word = self.mem.r16(address)
        return word - 0x10000 if word & 0x8000 else word

    def signed8(self, address):
        byte = self.mem.r8(address)
        return byte - 0x100 if byte & 0x80 else byte

    def walk_pictures(self):
        """The pictures the protection's records draw (PICTURE_RECORDS), the RLE maps of MAP_RECORDS, the scroll
        lists, and the RLE maps and picture scripts the code passes in A6 (RLE_MAP, PICTURE_SCRIPT)"""
        records = self.places[PICTURE_RECORDS]
        layout = self.analysis.symbols[records].layout
        for record in range(records, records + layout.record * layout.count, layout.record):
            for flag, picture in ((8, 12), (9, 16)):
                self.picture(self.mem.r32(record + picture), self.mem.r8(record + flag) & 0x80)
        for name in MAP_RECORDS:
            records = self.places[name]
            layout = self.analysis.symbols[records].layout
            for record in range(records, records + layout.record * layout.count, layout.record):
                for offset in layout.data:
                    self.picture(self.mem.r32(record + offset), False)
        self.scroll_lists()
        for address, values in self.arguments(RLE_MAP, ("A6",)):
            if values.get("A6"):
                self.rle_map(values["A6"])
        for address, values in self.arguments(PICTURE_SCRIPT, ("A6",)):
            if values.get("A6"):
                self.picture_script(values["A6"])
            else:
                self.problems.append(f"{address:06X} starts a picture script from A6 the walk does not know")
        for start in UNSTARTED_SCRIPTS:
            self.picture_script(start)

    def walk_areas(self):
        """The areas' records and what they point at: each layer's map (or its chunks and their list), the
        metatiles its entries name, the attributes of the word entries' metatiles, and the lists by position"""
        records = []
        at = AREA_TABLE
        while not records or at < min(records):
            records.append(self.long(at))
            at += 4
        self.claim(AREA_TABLE, at, "area table")
        self.areas = len(records)
        sets = {}                   # {metatiles: the most its maps name}
        attributes = 0
        for record in records:
            self.claim(record, record + AREA_RECORD, "area record")
            for shift, width, length, metatiles, read, data_end, read_end, data, chunk_list in AREA_LAYERS:
                size = 2 if (self.mem.r8(record) >> shift) & 2 else 1
                width = self.mem.r8(record + width)
                rows = (self.mem.r16(record + length) + 0xFF) >> 8
                metatiles, read, data_end = self.long(record + metatiles), self.long(record + read), self.long(record + data_end)
                read_end, data, chunk_list = self.long(record + read_end), self.long(record + data), self.long(record + chunk_list)
                if self.in_program(read):
                    if (read, read_end) != (data, data_end):
                        self.problems.append(f"area {record:06X}: its map {read:06X}-{read_end:06X} is not its data "
                                             f"{data:06X}-{data_end:06X}")
                    self.claim(data, data_end, "map")
                else:
                    names = [self.mem.r8(at) for at in range(chunk_list, chunk_list + rows * width)]
                    self.claim(chunk_list, chunk_list + rows * width, "chunk list")
                    if max(names) * CHUNK * size > data_end - data:
                        self.problems.append(f"area {record:06X}: its list {chunk_list:06X} names chunk {max(names)}, "
                                             f"past its data {data:06X}-{data_end:06X}")
                    self.claim(data, data_end, "map chunks")
                entries = [self.mem.r16(at) if size == 2 else self.mem.r8(at) for at in range(data, data_end, size)]
                if size == 2:
                    attributes = max([attributes] + [entry >> 9 for entry in entries])
                    entries = [entry & METATILE_MASK for entry in entries]
                sets[metatiles] = max(sets.get(metatiles, 0), max(entries) + 1)
            for field, record_size, kind in AREA_LISTS:
                first = at = self.long(record + field)
                while self.mem.r16(at) != END_OF_LIST and self.in_program(at):
                    at += record_size
                self.claim(first, at + 2, kind)
        # each layer's metatiles (some run into the next layer's: area 4's first names 265, in area 5's), and up to
        # the next layer's the ones after its highest that no map names
        for first, count in sets.items():
            self.claim(first, first + count * METATILE, "metatiles")
        starts = sorted(sets)
        for first, after in zip(starts, starts[1:]):
            stop = first + sets[first] * METATILE
            if 0 < after - stop <= UNUSED_METATILES * METATILE and not (after - stop) % METATILE \
                    and not self.code(stop, after) and not any(at in self.owner for at in range(stop, after)):
                self.leftovers.append((stop, after, "metatile"))
        self.claim(ATTRIBUTES, ATTRIBUTES + (attributes + 1) * ATTRIBUTE_RECORD, "metatile attributes")
        words = max(self.mem.r8(at) for at in range(ATTRIBUTES, ATTRIBUTES + (attributes + 1) * ATTRIBUTE_RECORD))
        self.claim(ATTRIBUTE_WORDS, ATTRIBUTE_WORDS + (words + 1) * 2, "attribute words")

    def palette_record(self, record, size=None):
        """A palette record (PALETTE_COPIER): its word of bits, a list's address for each of bits 0-3 (or the
        record's fixed 'size'), each list as many palettes' addresses as the bit takes"""
        bits = self.mem.r16(record)
        at = record + 2
        for bit, count in enumerate(PALETTES_BY_BIT):
            if bits & 1 << bit:
                self.palette_list(self.long(at), count)
                at += 4
        self.claim(record, record + (size or at - record), "palette record")

    def palette_list(self, first, count):
        if not self.claim(first, first + count * 4, "palette list"):
            return
        for at in range(first, first + count * 4, 4):
            palette = self.long(at)
            self.claim(palette, palette + PALETTE, "palettes")

    def walk_palettes(self):
        """The palette records the code passes in A6, 05BED0's, and the areas' steps (PALETTE_STEPS)"""
        for address, values in self.arguments(PALETTE_COPIER, ("A6",)):
            record = values.get("A6")
            if record is None or not self.in_program(record):
                held = self.held(address, "A6")
                record = next(iter(held))[1] if held and len(held) == 1 else None
            if record is not None and self.in_program(record):
                self.palette_record(record)
        entries = []
        at = PALETTE_RECORDS
        while not entries or at < min(entries):
            entries.append(self.long(at))
            at += 4
        self.claim(PALETTE_RECORDS, at, "palette table")
        for entry in entries:
            for step in range(STEPS):
                self.palette_record(entry + step * PALETTE_RECORD, PALETTE_RECORD)
        for first, size, kind in STEP_BITS:
            self.claim(first, first + size, kind)
        for table, first_bit in PALETTE_STEPS:
            self.claim(table, table + self.areas * 4, "palette table")
            for area in range(self.areas):
                steps = self.long(table + area * 4)
                read = [step for step in range(STEPS) if step + first_bit < len(PALETTES_BY_BIT)]
                self.claim(steps, steps + len(read) * 4, "palette steps")
                for step in read:
                    self.palette_list(self.long(steps + step * 4), PALETTES_BY_BIT[step + first_bit])

    def fade(self, record):
        count = self.mem.r16(record)
        stop = record + (4 + count * FADE_ENTRY if count else 2)
        if not self.claim(record, stop, "fade"):
            return
        for entry in range(record + 4, stop, FADE_ENTRY):
            palette = self.long(entry + 2)
            self.claim(palette, palette + PALETTE, "palettes")

    def cycles(self, record):
        count = self.mem.r16(record)
        if not self.claim(record, record + 2 + count * 4, "colour cycles"):
            return
        for entry in range(record + 2, record + 2 + count * 4, 4):
            script = self.long(entry)
            self.claim(script, script + 2, "colour cycle")
            self.cycle_steps(script + 2)

    def cycle_steps(self, start):
        """A colour cycle's steps from 'start', on to its end, a hold, a jump (and where it jumps) or a step that
        turns it around"""
        todo, seen = [start], set()
        while todo:
            at = todo.pop()
            if at in seen:
                continue
            seen.add(at)
            first = at
            while True:
                flags = self.mem.r8(at)
                if flags & 0x40:
                    todo.append(self.long(at + 2))
                    at += 6
                    break
                if flags & 0xA0:               # (the flags and a byte: 80 00 at 011498, then 01149C's record)
                    at += 2
                    break
                at += CYCLE_STEP
                if flags & 0x10:
                    break
            self.claim(first, at, "colour cycle")

    def is_palette_list(self, first, count):
        return all(self.in_program(self.long(at)) and not self.long(at) & 1 and not self.mem.r8(at)
                   for at in range(first, first + count * 4, 4))

    def unreached_palettes(self):
        """The palette records and fades no code passes and no long holds, between the palettes' data walked:
        walked where one starts a gap and fits in it, its lists' entries all addresses in the program; and
        between other data, a fade whose palettes follow it one after another up to the gap's end (06FC48, after
        06FC08's frames)"""
        family = LEFTOVER_FAMILIES["palette"]
        found = True
        while found:
            found = False
            starts = sorted(self.spans)
            for before, after in zip(starts, starts[1:]):
                stop, kind = self.spans[before]
                if stop >= after or stop in self.owner or self.code(stop, after):
                    continue
                if kind not in family or self.spans[after][1] not in family:
                    count = self.mem.r16(stop)
                    at = stop + 4 + count * FADE_ENTRY
                    if 0 < count <= 16 and self.mem.r16(stop + 2) <= 8 and at + count * PALETTE == after and all(
                            self.long(stop + 4 + n * FADE_ENTRY + 2) == at + n * PALETTE for n in range(count)):
                        self.fade(stop)
                        self.unreached_palette_data.append((stop, "fade"))
                        found = True
                    continue
                bits, lists = self.mem.r16(stop), []
                at = stop + 2
                for bit, count in enumerate(PALETTES_BY_BIT):
                    if bits & 1 << bit:
                        lists.append((self.long(at), count))
                        at += 4
                if 0 < bits < 0x20 and lists and at <= after and \
                        all(not self.mem.r8(stop + 2 + 4 * n) for n in range(len(lists))) and \
                        all(self.is_palette_list(first, count) for first, count in lists):
                    self.palette_record(stop)
                    self.unreached_palette_data.append((stop, "palette record"))
                    found = True
                    continue
                count = self.mem.r16(stop)
                at = stop + 4 + count * FADE_ENTRY
                if 0 < count <= 16 and self.mem.r16(stop + 2) <= 8 and at <= after and all(
                        self.in_program(self.long(entry + 2)) and not self.mem.r8(entry + 2)
                        and not self.long(entry + 2) & 1 for entry in range(stop + 4, at, FADE_ENTRY)):
                    self.fade(stop)
                    self.unreached_palette_data.append((stop, "fade"))
                    found = True

    def walk_colours(self):
        """The fades and the colour cycles the code passes in A6, and the areas' (AREA_FADES, AREA_CYCLES)"""
        for target, walk in tuple((fade, self.fade) for fade in FADES) + tuple((cycles, self.cycles) for cycles in CYCLES):
            for address, values in self.arguments(target, ("A6",)):
                if values.get("A6") is not None and self.in_program(values["A6"]):
                    walk(values["A6"])
        for table, walk in ((AREA_FADES, self.fade), (AREA_CYCLES, self.cycles)):
            self.claim(table, table + self.areas * 4, "palette table")
            for area in range(self.areas):
                walk(self.long(table + area * 4))

    def pointer_table(self, table):
        """The longs of a table up to its lowest entry above it"""
        entries, at = [], table
        while not any(entry > table for entry in entries) or at < min(entry for entry in entries if entry > table):
            entries.append(self.long(at))
            at += 4
        return entries, at

    def player_script(self, start):
        todo, seen = [start], set()
        while todo:
            at = todo.pop()
            if at in seen:
                continue
            seen.add(at)
            first = at
            while at - first < MAX_PLAYER_SCRIPT:
                flags = self.mem.r8(at + 3)
                at += PLAYER_STEP
                if flags & 0x40:
                    todo.append(self.long(at))
                    at += 4
                    break
                if not flags or flags & 0x80:   # (a 0 delay or bit 7 holds it: 05530E, 055310 "bmi $55354", 055312 "beq $5535a")
                    break
            else:
                self.problems.append(f"player script at {first:06X} runs on past {at:06X}")
            self.claim(first, at, "player script")

    def sprite_stream(self, start):
        todo, seen = [start], set()
        while todo:
            at = todo.pop()
            if at in seen:
                continue
            seen.add(at)
            first = at
            while at - first < MAX_SPRITE_STREAM:
                command = self.mem.r8(at)
                if command == 0xFF:
                    at += 2
                    break
                if command == 0x80:
                    todo.append(self.long(at + 2))
                    at += 6
                    break
                at += SPRITE_STEP
            else:
                self.problems.append(f"sprite stream at {first:06X} runs on past {at:06X}")
            self.claim(first, at, "sprite stream")

    def walk_sprite_streams(self):
        """The sprite streams the code passes in A1, and the ones in their tables (SPRITE_STREAM_TABLES)"""
        for address, values in self.arguments(SPRITE_STREAM, ("A1",)):
            for kind, value in self.held(address, "A1") or ():
                if kind == "address" and self.in_program(value):
                    self.sprite_stream(value)
        for table, count, size in SPRITE_STREAM_TABLES:
            self.claim(table, table + count * size, "sprite stream table")
            for record in range(table, table + count * size, size):
                self.sprite_stream(self.long(record + size - 4))

    def walk_players(self):
        """The players' records, their animations and their scripts"""
        records, at = self.pointer_table(PLAYERS)
        self.claim(PLAYERS, at, "player records")
        for record in records:
            self.claim(record, record + PLAYER_RECORD, "player records")
            animations, stop = self.pointer_table(self.long(record + PLAYER_ANIMATIONS))
            self.claim(self.long(record + PLAYER_ANIMATIONS), stop, "player animation table")
            for animation in animations:
                parts = (self.mem.r16(animation) & 0xFF) + 1
                self.claim(animation, animation + 2 + parts * PLAYER_PART, "player animation")
            scripts, stop = self.pointer_table(self.long(record + PLAYER_SCRIPTS))
            self.claim(self.long(record + PLAYER_SCRIPTS), stop, "player script table")
            for script in scripts:
                self.player_script(script)

    def stores(self, places):
        """[(the instruction, the immediate)] of the code's "move.l #immediate, address" to the 'places'"""
        found = []
        for address, instruction in sorted(self.analysis.instructions.items()):
            operands = instruction.operands
            if instruction.mnemonic != "move" or instruction.size != "l" or len(operands) != 2 \
                    or operands[0].mode != "immediate" or operands[1].mode != "abs_long" \
                    or operands[1].value & 0xFFFFFF not in places:
                continue
            found.append((address, operands[0].value & 0xFFFFFF))
        return found

    def object_list(self, first):
        """A list of objects (05BF08): its bytes walked, and its objects' scripts"""
        count = self.mem.r16(first) + 1
        stop = first + 2 + count * OBJECT
        self.claim(first, stop, "object list")
        return [self.long(at + 4) for at in range(first + 2, stop, OBJECT)]

    def object_script(self, start):
        """An object's script (05BFBC) and the ones it goes on from, walked: the highest frame they show, -1 none"""
        if start in self.object_scripts:
            return self.object_scripts[start]
        todo, seen, highest = [start], set(), -1
        while todo:
            at = todo.pop()
            if at in seen:
                continue
            seen.add(at)
            first = at
            while at - first < MAX_OBJECT_SCRIPT:
                flags = self.mem.r8(at)
                at += 2
                if flags & 0x40:
                    todo.append(self.long(at))
                    at += 4
                    break
                if flags & 0x20:
                    at += 2
                if flags & 0x80:
                    break
                highest = max(highest, self.mem.r16(at))
                at += 2
            else:
                self.problems.append(f"object script at {first:06X} runs on past {at:06X}")
            self.claim(first, at, "object script")
        self.object_scripts[start] = highest
        return highest

    def unreached_object_lists(self, lists):
        """The lists of objects no code passes that end where a walked one starts: the word before their objects
        their count less one, every script's address in the program and not code; walked, added to 'lists'"""
        def fits(first, count):
            return self.mem.r16(first) == count - 1 and all(
                not script >> 24 and not script & 1 and self.in_program(script) and not self.code(script, script + 2)
                for script in (self.mem.r32(at + 4) for at in range(first + 2, first + 2 + count * OBJECT, OBJECT)))

        found = True
        while found:
            found = False
            for start in sorted(lists):
                for count in range(1, MAX_UNREACHED_OBJECTS + 1):
                    first = start - 2 - count * OBJECT
                    if self.code(first, start) or any(address in self.owner for address in range(first, start)):
                        break
                    if fits(first, count):
                        lists.add(first)
                        self.unreached_objects.append(first)
                        self.object_list(first)
                        found = True
                        break

    def walk_objects(self):
        """The lists of objects the code passes in A3 (OBJECT_LISTS) and the ones no code passes next to them, their
        scripts, and the tables of frames the code stores at FRAMES, each as far as its lists' highest frame"""
        lists = set()
        for target in OBJECT_LISTS:
            for address, values in self.arguments(target, ("A3",)):
                if values.get("A3") is not None and self.in_program(values["A3"]):
                    lists.add(values["A3"])
        for first in sorted(lists):
            self.object_list(first)
        self.unreached_object_lists(lists)
        tables = sorted({table for address, table in self.stores((FRAMES,))})
        if not tables:
            self.problems.append(f"no code stores a table of frames at {FRAMES:06X}")
            return
        for first in sorted(lists):
            highest = max((self.object_script(script) for script in self.object_list(first)), default=-1)
            table = min(tables, key=lambda table: abs(table - first))
            self.frame_tables[table] = max(self.frame_tables.get(table, -1), highest)
        for table in tables:
            highest = self.frame_tables.setdefault(table, -1)
            if highest < 0:
                self.problems.append(f"the frame table at {table:06X} has no list near it that shows a frame")
                continue
            self.claim(table, table + (highest + 1) * FRAME, "object frames")

    def text(self, start, form):
        """The text at 'start' (its first segment of the 'form'), walked: (its stop, None), or (None, why it is none)"""
        at, first_form = start, form
        while True:
            if form == BOOT_TEXT:
                if self.mem.r16(at) >= len(TEXT_RAM):
                    return None, f"a segment at {at:06X} for {self.mem.r16(at):04X}, not in the layers"
                at += 4
            else:
                if form != 2:
                    address = self.mem.r32(at)
                    if address not in TEXT_RAM:
                        return None, f"a segment at {at:06X} for {address:08X}, not in the layers"
                    at += 4
                at += 2 if form else 1
                form = 0
            for count in range(MAX_SEGMENT + 1):
                character = self.mem.r8(at)
                at += 1
                if character == 0x3F:
                    if self.claim(start, at, "text"):
                        self.text_forms[start].add(first_form)
                    return at, None
                if character == 0x2F:
                    break
            else:
                return None, f"a segment of more than {MAX_SEGMENT} characters before {at:06X}"

    def text_table(self, table, form):
        """A table of texts, as far as its lowest entry above it, and its texts"""
        entries, stop = self.pointer_table(table)
        self.claim(table, stop, "text table")
        for number, entry in enumerate(entries):
            stop, why = self.text(entry, form)
            if stop is None:
                self.no_texts.append((table, number, entry, why))

    def walk_fonts(self):
        """The fonts' table (FONTS) and the fonts, each as far as the next one or the code"""
        self.claim(FONTS, FONTS + 4 * FONT_COUNT, "font table")
        fonts = sorted(self.long(FONTS + 4 * number) for number in range(FONT_COUNT))
        for first, after in zip(fonts, fonts[1:] + [None]):
            if after is None:
                after = next((at for at in range(first, first + 0x400) if at in self.analysis.owner), None)
                if after is None:
                    self.problems.append(f"font at {first:06X} runs on past {first + 0x400:06X}")
                    continue
            self.claim(first, after, "font")

    def walk_texts(self):
        """The fonts, the tables of texts the routines index (TEXT_TABLES) and the texts or tables of them the code
        passes the readers in A6 (TEXT_READERS)"""
        self.walk_fonts()
        walked = set()
        for table, form in TEXT_TABLES:
            self.text_table(table, form)
            walked.add(table)
        for reader, form in TEXT_READERS:
            for address, values in self.arguments(reader, ("A6",)):
                for kind, value in self.held(address, "A6") or ():
                    if kind == "address" and self.in_program(value):
                        stop, why = self.text(value, form)
                        if stop is None:
                            self.problems.append(f"{address:06X} passes {reader:06X} the text at {value:06X}, "
                                                 f"which is none: {why}")
                    elif kind == "entry" and value not in walked:
                        self.text_table(value, form)
                        walked.add(value)
        for address, values in self.arguments(BOOT_TEXTS, ("A5",)):
            if values.get("A5") is not None and self.in_program(values["A5"]):
                stop, why = self.text(values["A5"], BOOT_TEXT)
                if stop is None:
                    self.problems.append(f"{address:06X} passes {BOOT_TEXTS:06X} the text at {values['A5']:06X}, "
                                         f"which is none: {why}")
        for address, values in self.arguments(BOOT_TEXT_TABLES, ("A5",)):
            if values.get("A5") is not None and self.in_program(values["A5"]) and values["A5"] not in walked:
                self.text_table(values["A5"], BOOT_TEXT)
                walked.add(values["A5"])

    # ---- spawns ----

    def spawn_list(self, start):
        """A list of SPAWN_ENTRY-byte entries from 'start', up to the one that ends it, which it includes"""
        at = start
        while at < start + 0x1000 and not self.code(at, at + SPAWN_ENTRY):
            if self.mem.r16(at) & SPAWN_END == SPAWN_END:
                self.claim(start, at + SPAWN_ENTRY, "spawn list")
                return
            at += SPAWN_ENTRY
        self.problems.append(f"spawn list at {start:06X}: no end")

    def spawn_script(self, start):
        """The spawn script at 'start': a 0 word (a type no list has), or a header and its steps, a wait apart"""
        if self.mem.r16(start) == 0:
            self.claim(start, start + 2, "spawn script")
            return
        count = self.mem.r8(start + 3)
        if count == 0:
            self.problems.append(f"spawn script at {start:06X}: no steps")
            return
        at = start + SPAWN_HEADER
        for number in range(count):
            at += 3 if self.mem.r8(at + 1) == 0 else 5
            if number < count - 1:
                at += 1
        self.claim(start, at, "spawn script")

    def child_script(self, start):
        """The steps of the child script at 'start' and of the ones its jumps go on from, each up to its end step, its
        jump, the first step that is code or names no slot record or no type, or a place the code names that starts no
        child script (0252EA passes 10 one-step scripts from 0253DA one by one, and 02542A after them to 00C388)"""
        seen, pending = set(), [start]
        while pending:
            origin = pending.pop()
            if origin in seen:
                continue
            seen.add(origin)
            at = origin
            while not self.code(at, at + 2) and (at == origin or at not in self.named or at in self.script_starts):
                flags = self.mem.r8(at)
                if flags & 0x80:
                    at += 2
                    break
                if flags & 0x40:
                    if self.in_program(self.long(at + 2)):
                        pending.append(self.long(at + 2))
                    at += 6
                    break
                if self.code(at, at + CHILD_STEP) or self.mem.r8(at + 2) & 0x0F >= self.slots \
                        or self.mem.r8(TYPE_COUNTS + self.signed8(at + 3)) == 0:
                    break
                at += CHILD_STEP
            if at > origin:
                self.claim(origin, at, "child script")
            else:
                self.problems.append(f"child script at {origin:06X}: no step")

    def walk_spawns(self):
        """The tables the spawns read, the scroll's lists and the spawn scripts, the timed spawns, and the child scripts
        the code passes in A6 (or a table of them) and the pool's SCRIPT_STEP records hold"""
        while self.slots < 16 and not self.code(OBJECT_SLOTS + OBJECT_SLOT * self.slots,
                                                OBJECT_SLOTS + OBJECT_SLOT * (self.slots + 1)):
            self.slots += 1
        self.claim(OBJECT_SLOTS, OBJECT_SLOTS + OBJECT_SLOT * self.slots, "object slots")
        for base in TYPE_TABLES:
            self.claim(base - 128, base + 128, "object type bytes")
        self.claim(VECTORS, VECTORS + VECTOR * VECTOR_COUNT, "direction vectors")
        self.claim(SPAWN_LISTS, SPAWN_LISTS + 8 * AREA_COUNT, "spawn list table")
        self.claim(SPAWN_SHIFTS, SPAWN_SHIFTS + 2 * AREA_COUNT, "spawn list shifts")
        for start in sorted({self.long(at) for at in range(SPAWN_LISTS, SPAWN_LISTS + 8 * AREA_COUNT, 4)}):
            self.spawn_list(start)
        table = range(SPAWN_SCRIPTS - 4 * SPAWN_TYPES, SPAWN_SCRIPTS + 4 * SPAWN_TYPES, 4)
        self.claim(table.start, table.stop, "spawn script table")
        for start in sorted({self.long(at) for at in table}):
            self.spawn_script(start)
        for address, values in self.arguments(TIMED_SPAWNS, ("A5",)):
            if values.get("A5") is not None and self.in_program(values["A5"]):
                self.claim(values["A5"], values["A5"] + TIMED_SPAWN, "timed spawn")
            else:
                self.problems.append(f"{address:06X} calls {TIMED_SPAWNS:06X} with A5 unknown")
        # the child scripts' starts, all of them before any is walked (a script runs on across the starts of others)
        starts, tables = [], {}

        def add_start(start, source):
            starts.append(start)
            self.script_sources[start].add(source)

        for target in SCRIPTS:
            for address, values in self.arguments(target, ("A6",)):
                if values.get("A6") is not None and self.in_program(values["A6"]):
                    add_start(values["A6"], address)
                # and every value the analysis says A6 can hold there (01E956 picks one of five before 01E996's call);
                # 024326, in SCRIPT_STEP, has none: the pool's records hold its scripts, below
                for kind, value in self.held(address, "A6") or ():
                    if kind == m68000_analysis.CONSTANT and self.in_program(value):
                        add_start(value, address)
                    elif kind == m68000_analysis.ENTRY and value not in tables:
                        tables[value] = self.pointer_table(value)
                        for entry in tables[value][0]:
                            if self.in_program(entry):
                                add_start(entry, address)
        for at in range(m68000_analysis.CODE_START, m68000_analysis.CODE_END - 8, 2):
            if self.mem.r32(at) == SCRIPT_STEP and not self.code(at, at + 8) and self.in_program(self.long(at + 4)):
                add_start(self.long(at + 4), at)
        self.script_starts = set(starts)
        self.named = {operand.value & 0xFFFFFF for instruction in self.analysis.instructions.values()
                      for operand in instruction.operands if operand.mode in ("abs_long", "abs_short", "pc_disp",
                                                                              "immediate")}
        for table, (entries, stop) in sorted(tables.items()):
            self.claim(table, stop, "child script table")
        for start in starts:
            self.child_script(start)

    def walk_child_waits(self):
        """The bytes of code 013DA8 reads as the wait of the step after a first step taken at once (CHILD_WAIT): a
        start's only when the code passes it, or a record of the pool that a step list names does (after
        walk_step_records, which tells the unused ones apart), and nothing says it is unproven"""
        for start, found in sorted(self.script_sources.items()):
            sources = [source for source in sorted(found) if source not in self.owner
                       or self.spans[self.owner[source]][1] != "unused step"]
            flags = self.mem.r8(start)
            if not sources or start in CHILD_UNPROVEN or flags & 0x80 or self.mem.r8(start + 1) != CHILD_WAIT:
                continue
            step = start
            if flags & 0x40:                # (013D8C: the step it goes on from is taken, whatever its bit 7 says)
                step = self.long(start + 2)
                if not self.in_program(step):
                    continue
            wait = step + CHILD_STEP + 1
            if self.code(wait, wait + 1):
                self.code_reads[wait] = (wait + 1, "child script wait", sources)

    # ---- the demos, the word maps and the scores ----

    def walk_demos(self):
        """The demos' table and records, the table of their players' inputs, and the input streams, each up to its last
        pair that is not 00 00, and the zero pairs after it up to the next one, unused"""
        entries, stop = self.pointer_table(DEMOS)
        self.claim(DEMOS, stop, "demo table")
        for entry in entries:
            self.claim(entry, entry + DEMO, "demo")
        table = range(DEMO_INPUTS, DEMO_INPUTS + 4 * DEMO_PLAYERS * len(entries), 4)
        self.claim(table.start, table.stop, "demo inputs table")
        streams = sorted({self.long(at) for at in table})
        for start, after in zip(streams, streams[1:] + [None]):
            at = start
            while at < start + MAX_DEMO_INPUTS and at != after and not self.code(at, at + 2) and at not in self.owner:
                at += 2
            if at == start + MAX_DEMO_INPUTS:
                self.problems.append(f"demo inputs at {start:06X}: no end")
                continue
            last = max((pair for pair in range(start, at, 2) if self.mem.r16(pair)), default=None)
            if last is None:
                self.problems.append(f"demo inputs at {start:06X}: no input")
                continue
            self.claim(start, last + 2, "demo inputs")
            if at > last + 2:
                self.claim(last + 2, at, "unused demo inputs")

    def word_map(self, start):
        """Where the word map at 'start' ends (after its FF pair), or None if it is none"""
        for at in range(start, start + MAX_WORD_MAP, 2):
            if self.code(at, at + 2):
                return None
            if self.mem.r8(at + 1) == 0xFF:
                return at + 2
        return None

    def walk_word_maps(self):
        """The word maps the code passes the routines of WORD_MAPS, and after them the ones no code passes that end at
        the code or at something walked (unreached_word_maps)"""
        for routine, register in WORD_MAPS:
            for address, values in self.arguments(routine, (register,)):
                start = values.get(register)
                if start is not None and self.in_program(start):
                    stop = self.word_map(start)
                    if stop is None:
                        self.problems.append(f"{address:06X} passes {routine:06X} the word map at {start:06X}, which "
                                             f"is none")
                    else:
                        self.claim(start, stop, "word map")
        for stop in sorted({stop for stop, kind in self.spans.values() if kind == "word map"}):
            while not self.code(stop, stop + 1) and stop not in self.owner:
                after = self.word_map(stop)
                if after is None or not (self.code(after, after + 1) or after in self.owner):
                    break
                self.claim(stop, after, "word map")
                self.unreached_word_maps.append(stop)
                stop = after

    def walk_scores(self):
        """The scores at the start: their table and the record each of its longs points at"""
        self.claim(SCORES, SCORES + 4 * SCORE_COUNT, "score table")
        for number in range(SCORE_COUNT):
            self.claim(self.long(SCORES + 4 * number), self.long(SCORES + 4 * number) + SCORE, "default score")

    # ---- 013024's step lists ----

    def walk_step_lists(self):
        """STEP_LISTS' table and its lists, grouped by their base: each runs to the next or to the base, and the ones
        no entry names are found by the base's long among them (unreached_step_lists)"""
        table = range(STEP_LISTS - 4 * STEP_LISTS_BELOW, STEP_LISTS + 4 * STEP_LISTS_ABOVE, 4)
        self.claim(table.start, table.stop, "step list table")
        by_base = defaultdict(set)
        for entry in {self.long(at) for at in table}:
            if entry and self.in_program(entry):
                by_base[self.long(entry)].add(entry)
        for base in sorted(by_base):
            starts = sorted(by_base[base])
            for at in range(starts[0] + 4, base - 3, 2):
                if self.long(at) == base and at not in by_base[base] and at not in self.owner:
                    starts.append(at)
                    self.unreached_step_lists.append(at)
            starts.sort()
            if base <= starts[-1]:
                self.problems.append(f"step lists of {base:06X}: the base is not after them")
                continue
            for start, stop in zip(starts, starts[1:] + [base]):
                self.claim(start, stop, "step list")

    # ---- the small tables, the lists and records of the last read data ----

    def walk_player_offsets(self):
        """The player offset tables and their records, each entry's bytes a multiple of PLAYER_OFFSET"""
        tables = sorted({value[1] for value in self.held(PLAYER_OFFSETS, "A2")
                         if value[0] == m68000_analysis.CONSTANT} |
                        {value[1] + PLAYER_HALF for value in self.held(PLAYER_OFFSETS, "A2")
                         if value[0] == m68000_analysis.CONSTANT})
        for table in tables:
            if not self.in_program(table) or self.long(table) != table + 4 * OFFSET_PLAYERS:
                continue
            entries = [self.long(table + 4 * i) for i in range(OFFSET_PLAYERS)]
            if any(b <= a for a, b in zip(entries, entries[1:])):
                continue
            self.claim(table, table + 4 * OFFSET_PLAYERS, "player offset table")
            for i in range(OFFSET_PLAYERS):
                start = entries[i]
                stop = entries[i + 1] if i + 1 < OFFSET_PLAYERS else start + (entries[i] - entries[i - 1])
                n = stop - start
                if n % PLAYER_OFFSET:
                    self.problems.append(f"player offsets at {table:06X}: entry {i} is {n} bytes")
                    continue
                self.claim(start, stop, "player offsets")


    def walk_sprite_lists(self):
        """The sprite lists and their tables, each a word count of SPRITE_LIST_RECORD-byte records, and after them the
        ones no code passes that end at the code or at something walked (unreached_sprite_lists)"""
        lists = set()
        for value in self.held(SPRITE_LISTS, "A6"):
            if value[0] == m68000_analysis.CONSTANT and self.in_program(value[1]):
                lists.add(value[1])
            elif value[0] == m68000_analysis.ENTRY:
                entries, stop = self.pointer_table(value[1])
                self.claim(value[1], stop, "sprite list table")
                lists.update(entry for entry in entries if self.in_program(entry))
        for start in sorted(lists):
            count = self.mem.r16(start)
            if count == 0 or count > MAX_SPRITE_LIST:
                self.problems.append(f"sprite list at {start:06X}: {count} records")
                continue
            self.claim(start, start + 2 + SPRITE_LIST_RECORD * count, "sprite list")
        for stop in sorted({stop for stop, kind in self.spans.values()
                            if kind in ("sprite list", "sprite list table")}):
            at = stop
            while not self.code(at, at + 1) and at not in self.owner:
                count = self.mem.r16(at)
                if count == 0 or count > MAX_SPRITE_LIST:
                    break
                end = at + 2 + SPRITE_LIST_RECORD * count
                if any(self.code(b, b + 1) or b in self.owner for b in range(at, end, 2)):
                    break
                if self.code(end, end + 1) or end in self.owner:
                    self.claim(at, end, "sprite list")
                    self.unreached_sprite_lists.append(at)
                    at = end
                else:
                    break

    def walk_queued_words(self):
        """The queued words from each start up to the first FFFF, included, and after them the lists no code passes
        that end at the code or at something walked (unreached_queued_words)"""
        for start in sorted({value[1] for value in self.held(QUEUED_WORDS, "A5")
                             if value[0] == m68000_analysis.CONSTANT and self.in_program(value[1])}):
            at = start
            while at < start + MAX_QUEUED_WORDS and self.mem.r16(at) != 0xFFFF:
                if self.code(at, at + 2) or at in self.owner:
                    break
                at += 2
            if at >= start + MAX_QUEUED_WORDS or self.mem.r16(at) != 0xFFFF or self.code(at, at + 2):
                self.problems.append(f"queued words at {start:06X}: no end")
                continue
            self.claim(start, at + 2, "queued words")
        for stop in sorted({stop for stop, kind in self.spans.values() if kind == "queued words"}):
            at = stop
            while not self.code(at, at + 1) and at not in self.owner:
                start = at
                found = False
                while at < start + MAX_QUEUED_WORDS:
                    if self.code(at, at + 2) or at in self.owner:
                        break
                    if self.mem.r16(at) == 0xFFFF:
                        found = True
                        break
                    at += 2
                if not found:
                    break
                end = at + 2
                if self.code(end, end + 1) or end in self.owner:
                    self.claim(start, end, "queued words")
                    self.unreached_queued_words.append(start)
                    at = end
                else:
                    break

    def walk_checksums(self):
        """The checksum areas and the checksum words they name"""
        self.claim(CHECKSUMS, CHECKSUMS + CHECKSUM_COUNT * CHECKSUM_AREA, "checksum areas")
        for i in range(CHECKSUM_COUNT):
            at = CHECKSUMS + i * CHECKSUM_AREA
            address = self.long(at + 6)
            self.claim(address, address + 2, "checksum")


    def walk_boxes(self):
        """The boxes the code reads from a register at each reader"""
        boxes = set()
        for reader, register in BOXES:
            boxes.update(value[1] for value in self.held(reader, register)
                         if value[0] == m68000_analysis.CONSTANT and self.in_program(value[1]))
        for box in sorted(boxes):
            self.claim(box, box + BOX, "box")


    def walk_rank_data(self):
        """The part records' rank fields and sprite lists, the rank pairs, and the rank bases and steps"""
        claimed = set()
        for name in PART_RECORD_TABLES:
            address = next((addr for addr, sym in self.analysis.symbols.items() if sym.name == name), None)
            if address is None:
                self.problems.append(f"no symbol {name}")
                continue
            symbol = self.analysis.symbols[address]
            for i in range(symbol.layout.count):
                record = address + i * symbol.layout.record
                for offset, size, kind in RANK_FIELDS:
                    block = self.long(record + offset)
                    if block not in claimed:
                        claimed.add(block)
                        self.claim(block, block + size, kind)
                sprites = self.long(record + RANK_SPRITES)
                if sprites not in claimed:
                    claimed.add(sprites)
                    count = self.mem.r8(sprites)
                    self.claim(sprites, sprites + 1 + PART_SPRITE * count, "part sprites")
        pairs = set()
        for reader in RANK_READERS:
            pairs.update(value[1] for value in self.held(reader, "A6")
                         if value[0] == m68000_analysis.CONSTANT and self.in_program(value[1]))
        for record in self.step_records():
            if self.long(record) == RANK_STEP:
                pairs.add(self.long(record + STEP))
        for pair in sorted(pairs):
            self.claim(pair, pair + 2 * RANK, "rank pairs")
        self.claim(RANK_BASES, RANK_BASES + RANK_BASE_COUNT, "rank bases")
        self.claim(RANK_STEP_TABLE, RANK_STEP_TABLE + 4 * RANK_STEP_COUNT, "rank step table")
        for i in range(RANK_STEP_COUNT):
            at = RANK_STEP_TABLE + 4 * i
            self.claim(self.long(at), self.long(at) + RANK_STEPS, "rank steps")


    def step_records(self):
        """The records 013024's step lists name, sorted and each once"""
        records = set()
        for first, (stop, kind) in self.spans.items():
            if kind != "step list":
                continue
            base = self.long(first)
            for at in range(first + 4, stop, 2):
                word = self.mem.r16(at)
                if word != 0xFFFF:
                    records.add(base + word)
        return sorted(records)


    def walk_step_records(self):
        """The records the step lists name, each to its handler's gap or STEP_ARGUMENTS, the next record or a long
        that is a handler; then the records no list names that follow them, the same way (unused step)"""
        records = self.step_records()
        handlers = {self.mem.r32(record) for record in records}
        gaps = {}
        for handler in handlers:
            distances = [records[i + 1] - records[i] for i, record in enumerate(records[:-1])
                         if self.mem.r32(record) == handler]
            if distances:
                gaps[handler] = min(distances)

        def record_size(handler):
            if handler in STEP_ARGUMENTS:
                return STEP + STEP_ARGUMENTS[handler]
            if handler in gaps:
                return gaps[handler]
            return STEP

        stops = []
        for i, record in enumerate(records):
            handler = self.long(record)
            stop = record + record_size(handler)
            if i + 1 < len(records):
                stop = min(stop, records[i + 1])
            at = record + STEP
            while at < stop:
                if self.mem.r32(at) in handlers:
                    stop = at
                    break
                at += 2
            self.claim(record, stop, "step")
            stops.append(stop)
        for i, record in enumerate(records):
            p = stops[i]
            while p not in self.owner and not self.code(p, p + 4) and self.mem.r32(p) in handlers:
                stop2 = p + record_size(self.long(p))
                cut = None
                for q in range(p + 1, stop2):
                    if q in self.owner or self.code(q, q + 1):
                        cut = q
                        break
                for q in range(p + STEP, stop2, 2):
                    if self.mem.r32(q) in handlers:
                        if cut is None or q < cut:
                            cut = q
                if cut is not None:
                    stop2 = cut
                self.claim(p, stop2, "unused step")
                p = stop2

    def walk_sequences(self):
        """The sequences from each start up to the first FFFF word, included"""
        for start in sorted({value[1] for value in self.held(SEQUENCES, "A6")
                             if value[0] == m68000_analysis.CONSTANT and self.in_program(value[1])}):
            at = start
            while at < start + MAX_SEQUENCE and self.mem.r16(at) != 0xFFFF:
                if self.code(at, at + SEQUENCE_STEP) or at in self.owner:
                    break
                at += SEQUENCE_STEP
            if at >= start + MAX_SEQUENCE or self.mem.r16(at) != 0xFFFF or self.code(at, at + 2):
                self.problems.append(f"sequence at {start:06X}: no end")
                continue
            self.claim(start, at + 2, "sequence")

    def run(self):
        for first, size, kind in FIXED:
            self.claim(first, first + size, kind)
        self.stream_poses = {}
        self.walk_animations()
        self.walk_part_records()
        self.walk_pictures()
        self.unreached_maps()
        self.walk_areas()
        self.walk_palettes()
        self.walk_colours()
        self.walk_players()
        self.walk_sprite_streams()
        self.walk_objects()
        self.walk_texts()
        self.unreached_palettes()
        self.walk_spawns()
        self.walk_demos()
        self.walk_word_maps()
        self.walk_scores()
        self.walk_step_lists()
        for first, size, kind in SMALL_TABLES:
            self.claim(first, first + size, kind)
        self.walk_player_offsets()
        self.walk_queued_words()        # (before the sprite lists: one no code passes ends at 002C88's words)
        self.walk_sprite_lists()
        self.walk_checksums()
        self.walk_boxes()
        self.walk_rank_data()
        self.walk_step_records()
        self.walk_child_waits()
        self.walk_sequences()
        self.walk_leftovers()


def spans(analysis):
    """For the coverage (the profile's DATA_WALK): {first: (stop, kind)} of what the walk reads"""
    walk = Walk(analysis)
    walk.run()
    return walk.spans


def load_reads(folder):
    """{pc: bytes it read} from every rom_reads.txt under 'folder'"""
    reads = defaultdict(set)
    for path in sorted(Path(folder).rglob("rom_reads.txt")):
        for line in path.read_text(encoding="ascii").splitlines():
            if not line.strip() or line.startswith("#"):
                continue
            pc, span = line.split()
            first, last = (int(value, 16) for value in span.split("-"))
            reads[int(pc, 16)].update(range(first, last + 1))
    return reads


def report(walk, reads=None):
    kinds = Counter()
    for first, (stop, kind) in walk.spans.items():
        kinds[kind] += stop - first
    parts = Counter(walk.parts.values())
    lines = ["Data walk", "=========", "",
             f"animation bases: {len(walk.bases)} (with a table: {len(walk.tables)}, "
             f"{sum(len(table) for table in walk.tables.values())} animations; parts: "
             + ", ".join(f"{count} x{number}" for count, number in sorted(parts.items())) + "), streams: "
             f"{sum(1 for read in walk.streams.values() if read)}, pose tables: {len(walk.pose_tables)}, poses: "
             f"{len(walk.poses)}, part records: {len(walk.part_records)}"]
    lines += [f"  {kind:<18} {count:7d} bytes" for kind, count in sorted(kinds.items())]
    lines.append(f"  {'total':<18} {sum(kinds.values()):7d} bytes")
    if reads is not None:
        walked = set(walk.owner)
        missed = defaultdict(set)
        for pc, read in reads.items():
            if any(pc in readers for readers in ENGINE_READERS):
                for address in read - walked:
                    # (not the vectors an interrupt reads meanwhile, nor the code, which is below)
                    if address >= m68000_analysis.CODE_START and address not in walk.analysis.owner:
                        missed[pc].add(address)
        total = set().union(*missed.values()) if missed else set()
        lines += ["", f"bytes the engines read in the scenarios that the walk did not reach: {len(total)}"]
        for pc, addresses in sorted(missed.items()):
            ordered = sorted(addresses)
            lines.append(f"  {pc:06X}  {len(ordered):6d}  {ordered[0]:06X}-{ordered[-1]:06X}")
        known = {address for first, (stop, _, _) in walk.code_reads.items() for address in range(first, stop)}
        read_code = sorted({(address, pc) for pc, read in reads.items() if pc != ROM_TEST
                            for address in read if address in walk.analysis.owner})
        missing = [(address, pc) for address, pc in read_code if address not in known]
        lines += ["", "bytes of code read as data in the scenarios: "
                  f"{len({address for address, _ in read_code})}, and not in the walk: "
                  f"{len({address for address, _ in missing})}"]
        lines += [f"  {address:06X}  by {pc:06X}" for address, pc in missing]
    lines += ["", f"bytes of code the program reads as data: "
              f"{sum(stop - first for first, (stop, _, _) in walk.code_reads.items())}"]
    lines += [f"  {first:06X}-{stop - 1:06X}  {kind}, from " + " ".join(f"{source:06X}" for source in sources)
              for first, (stop, kind, sources) in sorted(walk.code_reads.items())]
    unknown = sorted(walk.unknown_handlers.items())
    lines += ["", f"handlers streams name that HANDLERS lacks (the stream is none if it is not one): {len(unknown)}"]
    lines += [f"  {handler:06X}  by the streams at " + " ".join(f"{start:06X}" for start in sorted(starts))
              for handler, starts in unknown]
    lines += ["", f"the tables of steps a stream picks from (CHOICE_HANDLER), not walked: "
              + " ".join(f"{table:06X}" for table in sorted(walk.choice_tables))]
    lines += ["", f"RLE maps no walked source reaches, between the ones it does: {len(walk.unreached)}  "
              + " ".join(f"{first:06X}" for first in walk.unreached)]
    lines += ["", f"palette records and fades no code passes, between the ones it does: {len(walk.unreached_palette_data)}  "
              + " ".join(f"{first:06X} {kind}" for first, kind in walk.unreached_palette_data)]
    lines += ["", f"lists of objects no code passes, next to the ones it does: {len(walk.unreached_objects)}  "
              + " ".join(f"{first:06X}" for first in walk.unreached_objects)]
    lines += ["", "the tables of frames and their frames: "
              + "  ".join(f"{table:06X} {highest + 1}" for table, highest in sorted(walk.frame_tables.items()))]
    lines += ["", f"word maps no code passes, after the ones it does: {len(walk.unreached_word_maps)}  "
              + " ".join(f"{first:06X}" for first in walk.unreached_word_maps)]
    lines += ["", f"step lists no entry names, among the ones it does: {len(walk.unreached_step_lists)}  "
              + " ".join(f"{first:06X}" for first in walk.unreached_step_lists)]
    lines += ["", f"sprite lists no code passes, after the ones it does: {len(walk.unreached_sprite_lists)}  "
              + " ".join(f"{first:06X}" for first in walk.unreached_sprite_lists)]
    lines += ["", f"lists of queued words no code passes, after the ones it does: {len(walk.unreached_queued_words)}  "
              + " ".join(f"{first:06X}" for first in walk.unreached_queued_words)]
    lines += ["", f"entries of the texts' tables that are no text: {len(walk.no_texts)}"]
    lines += [f"  {table:06X} {number:3d}  {entry:06X}  {why}" for table, number, entry, why in walk.no_texts]
    lines += ["", f"unused bytes between a family's data, which nothing points at: {len(walk.leftovers)}"]
    lines += [f"  {first:06X}-{stop - 1:06X}  {stop - first:4d}  {name}" for first, stop, name in walk.leftovers]
    lines += ["", f"problems: {len(walk.problems)}"] + [f"  {problem}" for problem in walk.problems]
    return lines


def main():
    arguments = sys.argv[1:]
    reads_folder = None
    if "--reads" in arguments:
        position = arguments.index("--reads")
        if position + 1 >= len(arguments):
            raise SystemExit("Usage: python tools/data_walk.py [rom folder or .zip] [--reads FOLDER]")
        reads_folder = arguments[position + 1]
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    image = game_profile.rom.build_program(game_profile.rom.load_set(source))
    analysis = m68000_analysis.Analysis(image, m68000_analysis.load_symbols(ROOT / "symbols.txt"))
    analysis.run()
    walk = Walk(analysis)
    walk.run()
    lines = report(walk, load_reads(reads_folder) if reads_folder else None)
    out = ROOT / "build" / "listing"
    out.mkdir(parents=True, exist_ok=True)
    (out / "data_walk.txt").write_text("\n".join(lines) + "\n", encoding="ascii")
    print("\n".join(lines[:60]))


if __name__ == "__main__":
    main()
