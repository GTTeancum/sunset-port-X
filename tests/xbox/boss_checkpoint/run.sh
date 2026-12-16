#!/bin/sh
set -eu
if [ "$#" -ne 1 ]; then printf 'usage: %s REPO_ROOT\n' "$0" >&2; exit 2; fi
repo=$(cd "$1" && pwd)
here=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)
tmp=$(mktemp -d /tmp/ssr-reg.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/cache" "$tmp/synthetic" "$tmp/stock"
compile () {
    ${CC:-cc} -std=gnu11 -O2 -fno-strict-aliasing -Wall -Wextra -Werror -Wno-comment ${CFLAGS:-} \
      -DSSRIDERS_BOSS_CHECKPOINTS -DSSRIDERS_CONSOLE \
      -I "$repo/console" -I "$repo/runtime/include" -I "$repo/runtime/src" \
      -I "$repo/src" -I "$repo/tools/core/runtime/assets" \
      "$repo/console/boss_checkpoint.c" "$here/regression.c" "$@" ${LDFLAGS:-}
}
compile -o "$tmp/regression"
"$tmp/regression" "$tmp/cache"
"$tmp/regression" "$tmp/synthetic" emit
PYTHONDONTWRITEBYTECODE=1 python3 "$here/synthetic_bank.py" "$repo/ports/xbox/pack_boss_checkpoints.py" "$tmp/synthetic" "$tmp/bank.bin"
cat > "$tmp/bank.S" <<ASM
.section .rodata
.global ssriders_boss_pack_start, ssriders_boss_pack_end
ssriders_boss_pack_start:
.incbin "$tmp/bank.bin"
ssriders_boss_pack_end:
.section .note.GNU-stack,"",@progbits
ASM
compile -DSSRIDERS_BOSS_BUILTINS "$repo/runtime/src/inflate.c" "$tmp/bank.S" -o "$tmp/stock-regression"
"$tmp/stock-regression" "$tmp/stock" stock
