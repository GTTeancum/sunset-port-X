"""
Name:        check_structure.py
Description: runs the shared core's check_structure.py (tools/core) for this game
Version:     0.2.0
Created:     21-11-2026
Modified:    12-12-2026
Author:      Sebastian Toyos

The script is the core's (arcade-decomp, which tools/core holds); tools/game_profile.py tells it about this game.
Its usage is the core's, with the threads tools/decompile.py has:
  python tools/check_structure.py OUT_DIR [--sound] [--runs N] [--threads N]
  --threads   decompile in N threads (decompiler/threads.py: the same C with any number); half the processors by
              default, 16 at most

The decompiler runs as tools/decompile.py runs it, with tools/register_calls.py's targets of the calls the analysis
does not follow: without them some functions do not lift and there is nothing to check.
"""
import os
import runpy
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]

import register_calls  # noqa: E402
from decompiler import threads  # noqa: E402

threads.COUNT = min(16, max(1, (os.cpu_count() or 2) // 2))
if "--threads" in sys.argv:
    position = sys.argv.index("--threads")
    threads.COUNT = int(sys.argv[position + 1])
    del sys.argv[position:position + 2]
register_calls.add_to_analysis()
runpy.run_path(str(TOOLS / "core" / "check_structure.py"), run_name="__main__")
