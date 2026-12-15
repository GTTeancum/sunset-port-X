#!/usr/bin/env python3
"""Capture or verify the portable bank with the native private fixture."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from itertools import product
from pathlib import Path
import re
import subprocess

from bank import checked_key, fingerprint

SPAWN = re.compile(r"SPAWN stage=(\d+) mask=([\da-f]+) frame=(\d+) loop=(\d+) region=(\d+) health=(\d+)")
RESULT = re.compile(r"warp=(\d+) spawned=(\d+)")


def run_case(exe, rom, output, mode, case):
    stage, seat, rank, wide = case
    name = f"{stage}-{seat:x}-{rank}-{wide}"
    path = output / (name + ".arena")
    log = output / f"{name}.{mode}.txt"
    result = subprocess.run([str(exe), str(rom), str(path), str(stage), f"{seat:x}",
                             str(rank), str(wide), mode], cwd=exe.parent,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                            text=True, timeout=120)
    log.write_text(result.stdout, encoding="utf-8")
    if result.returncode:
        raise ValueError(f"{mode} failed: {log}")
    found = SPAWN.search(result.stdout)
    summary = RESULT.search(result.stdout)
    if (not found or not summary or int(found[1]) != stage or int(found[2], 16) != seat
            or int(found[4]) != 0 or int(found[5]) != 0
            or int(summary[1]) != int(mode == "replay") or summary[2] != found[3]):
        raise ValueError(f"Wrong native spawn: {log}")
    assets, recorded_stage, loop, seats, riders, recorded_rank, region, width = checked_key(path.read_bytes())
    if (recorded_stage + 1, seats, recorded_rank, width) != (stage, seat, rank, wide):
        raise ValueError(f"Wrong native checkpoint key: {path}")
    if mode == "replay":
        cold = SPAWN.search((output / (name + ".capture.txt")).read_text(encoding="utf-8"))
        if not cold or cold[6] != found[6]:
            raise ValueError(f"Native boss HP changed: {log}")
    return int(found[3])


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("mode", choices=("capture", "replay"))
    p.add_argument("fixture", type=Path)
    p.add_argument("rom", type=Path, help="Your original EAC ssriders.zip")
    p.add_argument("output", type=Path)
    p.add_argument("--jobs", type=int, default=6)
    p.add_argument("--ranks", nargs="+", type=int, choices=range(1, 9), default=range(1, 9))
    p.add_argument("--stages", nargs="+", type=int, choices=range(1, 9), default=range(1, 9))
    p.add_argument("--seats", nargs="+", type=lambda x: int(x, 16), choices=range(1, 16), default=range(1, 16))
    p.add_argument("--wide", nargs="+", type=int, choices=range(4), default=range(4))
    a = p.parse_args()
    if not 1 <= a.jobs <= 32:
        p.error("--jobs must be between 1 and 32")
    try:
        root = Path(__file__).resolve().parents[2]
        a.output.mkdir(parents=True, exist_ok=True)
        a.output = a.output.resolve()
        stamp = a.output / "producer.sha256"
        signature = fingerprint(root).hex() + "\n"
        if a.mode == "capture":
            if any(a.output.iterdir()):
                raise ValueError("Capture into an empty directory")
            stamp.write_text(signature, encoding="ascii")
        elif stamp.read_text(encoding="ascii") != signature:
            raise ValueError("These captures are not from this source revision")
        cases = list(product(sorted(set(a.stages)), sorted(set(a.seats)), sorted(set(a.ranks)), sorted(set(a.wide))))
        with ThreadPoolExecutor(a.jobs) as pool:
            frames = list(pool.map(lambda x: run_case(a.fixture.resolve(), a.rom.resolve(), a.output, a.mode, x), cases))
        print(f"{a.mode}: {len(frames)} native boss spawns, frames {min(frames)}–{max(frames)} from start")
    except (OSError, ValueError, subprocess.SubprocessError) as e:
        p.error(str(e))


if __name__ == "__main__":
    main()
