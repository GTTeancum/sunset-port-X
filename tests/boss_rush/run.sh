#!/bin/sh
set -eu
[ "$#" -eq 1 ] || { echo "usage: $0 REPO"; exit 2; }
repo=$(cd "$1" && pwd)
here=$(CDPATH='' cd -- "$(dirname -- "$0")" && pwd)
tmp=$(mktemp -d /tmp/srw6.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
mkdir "$tmp/captures" "$tmp/first-run"
compile () {
    ${CC:-cc} -std=gnu11 -O2 -Wall -Wextra -Werror -Wno-comment -fno-strict-aliasing ${CFLAGS:-} \
        -DSSRIDERS_CONSOLE -I "$repo/console" -I "$repo/src" -I "$repo/runtime/include" \
        -I "$repo/runtime/src" -I "$repo/tools/core/runtime/assets" \
        "$repo/console/boss_checkpoint.c" "$here/test.c" "$@" ${LDFLAGS:-}
}
compile -DSSRIDERS_BOSS_CAPTURE -o "$tmp/capture"
"$tmp/capture" "$tmp/captures"
PYTHONDONTWRITEBYTECODE=1 python3 "$here/make_tests.py" "$repo" "$tmp/captures" "$tmp"
compile -DSSRIDERS_BOSS_BANK "$repo/runtime/src/inflate.c" "$tmp/bank.c" -o "$tmp/stock"
compile -DSSRIDERS_BOSS_BANK -DINVALID_GLOBAL_HEADER "$repo/runtime/src/inflate.c" "$tmp/bad_header.c" -o "$tmp/reject_header"
(cd "$tmp/first-run" && "$tmp/stock" && "$tmp/reject_header")
test -z "$(ls -A "$tmp/first-run")"
echo "PASS: stock and fallback made no filesystem changes on an initially empty working directory."
