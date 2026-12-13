"""
Name:        decompile.py
Description: runs the shared core's decompile.py (tools/core) for this game: the 68000 program as readable C in
             src/, with the names of symbols.txt
Version:     0.2.2
Created:     21-11-2026
Modified:    12-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game
(DECOMPILER: the 68000's driver, m68000/decompile.py; the board's memory map, its interrupt handler's frame).
Its usage is the core's:
  python tools/decompile.py            src/ (game.h, ram.h, table.c and the functions' files)
  python tools/decompile.py --check    what does not lift
The C runs on the game's runtime (runtime/include/game/support.h), with its data from the assets.

The core's analysis finds where a call through a register goes only when the code loads the table's address into
the register itself. Some of this program's calls take their handler from a record whose address the code keeps
in memory (an object's field, a step list, a stream) or from a table indexed below its base: for those, the
targets are tools/register_calls.py's too (game_profile.REGISTER_CALLS), from symbols.txt's tables and the data the
assets name, beside any the analysis finds (013C0E's table has one more entry below its base).
"""
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

import register_calls  # noqa: E402

register_calls.add_to_analysis()
runpy.run_path(str(TOOLS / "core" / "decompile.py"), run_name="__main__")
