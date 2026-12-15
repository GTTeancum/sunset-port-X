#!/usr/bin/env bash
# Private developer capture. This fixture is never linked into the Xbox XBE.
set -euo pipefail
if [[ $# -ne 2 ]]; then
  echo "Usage: $0 /absolute/path/to/ssriders.zip /path/to/new-output-directory" >&2
  exit 2
fi
here="$(cd "$(dirname "$0")" && pwd)"
repo="$(cd "$here/../../.." && pwd)"
rom="$(realpath -e "$1")"
[[ -f "$rom" ]] || { echo "Use an authorized EAC ROM ZIP." >&2; exit 2; }
mkdir -p "$2"
output="$(cd "$2" && pwd)"
if [[ -n "$(find "$output" -mindepth 1 -maxdepth 1 -print -quit)" ]]; then
  echo 'The output directory must be empty for a true cold capture.' >&2
  exit 2
fi
[[ -f "$repo/tools/core/runtime/assets/apack.c" ]] ||
  { echo 'Initialize tools/core with git submodule update --init tools/core.' >&2; exit 2; }
jobs="${BOSS_JOBS:-6}"
ranks="${BOSS_RANKS:-1 2 3 4 5 6 7 8}"
if [[ ! "$jobs" =~ ^[1-9][0-9]*$ || ! "$ranks" =~ ^[1-8](\ [1-8])*$ ]]; then
  echo 'BOSS_JOBS must be positive, and BOSS_RANKS must be a space-separated list of 1–8.' >&2
  exit 2
fi
scratch="$(mktemp -d)"
trap 'rm -rf "$scratch"' EXIT
git -C "$repo" ls-files -z -- console runtime src |
  tar -C "$repo" --null -T - -cf - | tar -C "$scratch" -xf -
mkdir -p "$scratch"/{obj,tools}
ln -s "$repo/tools/core" "$scratch/tools/core"
ln -s "$output" "$scratch/cache" # The native cache writer has a short directory limit.
cp "$here/native_driver.c" "$scratch/native_driver.c"
cd "$scratch"
python3 "$here/capture_hooks.py" console/bounty.c
export CAPTURE_CC="${CC:-cc}"
export CAPTURE_FLAGS='-std=gnu11 -O2 -fno-strict-aliasing -Iruntime/include -Iruntime/src -Isrc -Isrc/sound -Itools/core/runtime/assets -Iconsole -DSSRIDERS_CONSOLE -DSSRIDERS_BOSS_CHECKPOINTS -DSSRIDERS_XBOX_FIXED_VIDEO'
export CAPTURE_VERSION='-DSSRIDERS_VERSION="1.0.3"'
sources=(native_driver.c runtime/src/{machine,video,script,sound,k053260,ym2151,game_data,inflate,rom_set,sound_cpu,sound_board,game_program,assets,assets_graphics,assets_sound,music,png,game,assets_pack,assets_layout,tasks}.c tools/core/runtime/assets/apack.c src/*.c src/*/*.c console/*.c)
printf '%s\0' "${sources[@]}" | xargs -0 -n1 -P"$jobs" bash -c '
  f="$1"
  if [[ "$f" != console/stub_wide.c ]]; then
    "$CAPTURE_CC" $CAPTURE_FLAGS "$CAPTURE_VERSION" -c "$f" -o "obj/${f//\//_}.o"
  fi
' _
"$CAPTURE_CC" -o generate obj/*.o -lm
export CAPTURE_EXE="$scratch/generate" CAPTURE_ROM="$rom" CAPTURE_OUT="$output"
mkdir "$output/logs-cold" "$output/logs-warm"
emit_keys() {
  for rank in $ranks; do
    for stage in {1..8}; do
      for seat in 1 2 3 4 5 6 7 8 9 a b c d e f; do
        printf '%s %s %s\n' "$stage" "$seat" "$rank"
      done
    done
  done
}
for mode in cold warm; do
  export CAPTURE_MODE="$mode"
  emit_keys | xargs -n3 -P"$jobs" bash -c '
    stage="$1" seat="$2" rank="$3" warm=0
    [[ "$CAPTURE_MODE" != warm ]] || warm=1
    log="$CAPTURE_OUT/logs-$CAPTURE_MODE/$stage-$seat-0-$rank.log"
    "$CAPTURE_EXE" "$CAPTURE_ROM" cache/ "$stage" "$seat" 0 "$rank" "$warm" > "$log" 2>&1 ||
      { echo "Failed $CAPTURE_MODE $stage/$seat/$rank; see $log" >&2; exit 1; }
  ' _
done
python3 "$here/verify_bank.py" "$output" --ranks $ranks \
  --cold-proofs "$output/logs-cold" --warm-proofs "$output/logs-warm" > "$output/verification.json"
cat "$output/verification.json"
