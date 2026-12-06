#!/usr/bin/env bash
# Builds the disc data files (data/, see docs/data_files.md) and compares each
# with the original disc's copy at $TBG_DISC_ROOT/root/<folder>/<file>.
set -e

if [ -f .env ]; then
  set -a
  . ./.env
  set +a
fi

if [ -z "$TBG_DISC_ROOT" ]; then
  echo "TBG_DISC_ROOT is not set; skipping the disc data check"
  exit 0
fi

python3 build.py

fail=0
cd build/output/disc
for f in */*; do
  if cmp "$f" "$TBG_DISC_ROOT/root/$f"; then
    echo "OK   $f"
  else
    echo "FAIL $f"
    fail=1
  fi
done
exit $fail
