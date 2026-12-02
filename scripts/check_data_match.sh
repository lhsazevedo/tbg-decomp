#!/usr/bin/env bash
# Builds the reference (matching) objects and the plain-build objects (serial
# logging off, as its debug-name string tables would cause false-positive
# diffs), then diffs each decompiled unit's data sections
# (every non-code section; code is expected to differ) via dcdiff.py.
#
# The set of checked units is derived: every unit built from C
# (build/output/src/*.obj) that also has an archived decompiled-asm reference
# (build/output_matching/asm/decompiled/<unit>.obj). Such a unit is expected
# to data-match, and a diff FAILS the build.
#
# Usage: check_data_match.sh [orig|reva] (default orig), the game version.
#
# NOT_MATCHING is the allowlist of exceptions -- units not yet data-matching,
# where a diff is only logged. Drop a unit from this list once its data matches.
set -e

NOT_MATCHING="
"

version=${1:-orig}
suffix=""
[ "$version" = orig ] || suffix="_$version"
regular_dir="build/output$suffix"
matching_dir="build/output_matching$suffix"

python3 build.py matching --version "$version"
python3 build.py --version "$version"

fail=0

is_allowlisted() {
  for u in $NOT_MATCHING; do [ "$u" = "$1" ] && return 0; done
  return 1
}

for c_obj in $(find "$regular_dir/src" -name "*.obj" | sort); do
  unit=$(basename "$c_obj" .obj)
  ref_obj="$matching_dir/asm/decompiled/${unit}.obj"
  [ -f "$ref_obj" ] || continue   # no decompiled-asm reference to match against

  echo "=== $unit ==="
  if python3 scripts/dcdiff.py "$ref_obj" "$c_obj"; then
    echo
    continue
  fi

  if is_allowlisted "$unit"; then
    echo "NOTE: $unit not data-matching yet (allowlisted), ignoring diff"
  else
    echo "FAIL: $unit is expected to data-match but its data differs"
    fail=1
  fi
  echo
done

echo "=== Imported symbols ==="
python3 scripts/check_imports.py "$regular_dir" || fail=1
echo

echo "=== Summary ==="
if [ $fail -eq 0 ]; then
  echo "All checked units data-match and import what the archive imports"
else
  echo "Some checked units do not data-match, or diverge on imports"
fi

exit $fail
