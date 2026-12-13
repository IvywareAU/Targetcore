#!/usr/bin/env bash
# Copyright © 2026 Khrustal & Mann
#              MELBOURNE, VICTORIA, AUSTRALIA, 3000
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or
# implied. See the License for the specific language governing
# permissions and limitations under the License.
#
# run_linux.sh -- Phase 4 of MFC_COLLECTIONS_PLAN.md on Linux: build the old and
# the new Msgcore + Targetcore in Release, run the benches against each,
# interleaved, write the comparison, then a TSan pass of the new side.
#
#   old = Msgcore $OLD_MC_REF + Targetcore $OLD_TC_REF   (shim CList/CMap, mfcshim.h)
#   new = Msgcore $NEW_MC_REF + Targetcore $NEW_TC_REF   (std containers)
#
# Unlike Windows, each side builds its OWN copy of the benches (same source,
# same compiler, same flags): the loader path baked in by the superbuild would
# otherwise have to be overridden per run.
#
# DO NOT RUN THIS WHILE ANYTHING ELSE LOADS THE MACHINE.
#
#   SRC=~/MSCS WORK=~/mfcstd-phase4 RUNS=10 CPUS=0-3 ./run_linux.sh [--quick] [--no-tsan] [--skip-build]
#
# SRC is an MSCS-shaped root (CMakeLists.txt, CMakePresets.json, Msgcore/,
# Targetcore/, MscsUnitTests/ as git clones). It is only READ: each side is a
# copy under $WORK, and only the copies are checked out at the side's refs.
set -euo pipefail

HERE="$(cd "$(dirname "$0")" && pwd)"
SRC="${SRC:-$HOME/MSCS}"
WORK="${WORK:-$HOME/mfcstd-phase4}"
RUNS="${RUNS:-10}"
CPUS="${CPUS:-0-3}"
OLD_TC_REF="${OLD_TC_REF:-origin/master}"
NEW_TC_REF="${NEW_TC_REF:-mfc-to-std}"
OLD_MC_REF="${OLD_MC_REF:-master}"
NEW_MC_REF="${NEW_MC_REF:-mfc-to-std}"
QUICK=0; TSAN=1; BUILD=1
for a in "$@"; do
  case "$a" in
    --quick) QUICK=1 ;;
    --no-tsan) TSAN=0 ;;
    --skip-build) BUILD=0 ;;
    *) echo "unknown argument $a"; exit 2 ;;
  esac
done
OUT="${OUT:-$WORK/results-$(date +%Y%m%d-%H%M)}"
mkdir -p "$WORK" "$OUT/old" "$OUT/new"
step() { echo "== $*"; }
fail() { echo "FAILED: $*"; exit 1; }

BENCHES="mfcstd_bench perf_fanout msgcore_bench msgstore_bench"

# ------------------------------------------------------------------ sources
prepare() {   # side tc_ref mc_ref
  local side="$1" tc="$2" mc="$3" t="$WORK/src-$1"
  if [ "$BUILD" = 1 ]; then
    rm -rf "$t"
    mkdir -p "$t"
    rsync -a --exclude 'build*/' --exclude 'out/' --exclude '.cache/' "$SRC/" "$t/"
    git -C "$t/Targetcore" fetch -q origin || true
    git -C "$t/Msgcore" fetch -q origin || true
    git -C "$t/Targetcore" reset -q --hard && git -C "$t/Targetcore" checkout -q --detach "$tc" || fail "Targetcore $tc"
    git -C "$t/Msgcore"    reset -q --hard && git -C "$t/Msgcore"    checkout -q --detach "$mc" || fail "Msgcore $mc"
    # The bench, as one more target of the copy's MscsUnitTests/perf
    cp "$HERE/mfcstd_bench.cpp" "$t/MscsUnitTests/perf/"
    cat >> "$t/MscsUnitTests/perf/CMakeLists.txt" <<'EOF'

# Phase 4 of MFC_COLLECTIONS_PLAN.md (added by run_linux.sh to its own copy)
if(TARGET msgcore AND TARGET targetcore AND TARGET p2pplatform)
    add_executable(mfcstd_bench mfcstd_bench.cpp)
    _mscs_test_common(mfcstd_bench)
    target_include_directories(mfcstd_bench PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(mfcstd_bench PRIVATE targetcore msgcore p2pplatform)
endif()
EOF
  fi
  echo "$side tc=$(git -C "$t/Targetcore" rev-parse --short HEAD) mc=$(git -C "$t/Msgcore" rev-parse --short HEAD)"
}
step "sources"
L_OLD="$(prepare old "$OLD_TC_REF" "$OLD_MC_REF")"; echo "   $L_OLD"
L_NEW="$(prepare new "$NEW_TC_REF" "$NEW_MC_REF")"; echo "   $L_NEW"
printf '{"old": "%s", "new": "%s", "unittests": "%s", "cxx": "%s"}\n' \
  "$L_OLD" "$L_NEW" "$(git -C "$SRC/MscsUnitTests" rev-parse --short HEAD)" "$(g++ --version | head -1)" > "$OUT/sides.json"

# ------------------------------------------------------------------ build
build() {   # side preset builddir
  local t="$WORK/src-$1"
  cmake --preset "$2" -S "$t" -B "$3" > "$3.configure.log" 2>&1 || fail "configure $1 $2 (see $3.configure.log)"
  cmake --build "$3" --target $BENCHES -j"$(nproc)" > "$3.build.log" 2>&1 || fail "build $1 $2 (see $3.build.log)"
}
if [ "$BUILD" = 1 ]; then
  step "build old (Release)"; build old linux-gcc-release "$WORK/build-old"
  step "build new (Release)"; build new linux-gcc-release "$WORK/build-new"
fi
bench_path() {   # side bench
  find "$WORK/build-$1" -type f -name "$2" -perm -u+x | head -1
}
for s in old new; do for b in $BENCHES; do [ -n "$(bench_path $s $b)" ] || fail "no $b in build-$s"; done; done

# ------------------------------------------------------------------ runs
#  tag|bench|arguments   (perf_fanout and the Msgcore benches: their
#  registrations in MscsUnitTests/perf/CMakeLists.txt)
CASES=(
  "mfcstd|mfcstd_bench|"
  "fanout_fan64|perf_fanout|fan 64 500 10000"
  "fanout_chain4|perf_fanout|chain 4 500 10000"
  "msgcore|msgcore_bench|1"
  "msgstore|msgstore_bench|1024"
)
if [ "$QUICK" = 1 ]; then
  RUNS=$(( RUNS < 2 ? RUNS : 2 )); export BENCH_QUICK=1
  CASES=( "mfcstd|mfcstd_bench|" "fanout_fan64|perf_fanout|fan 8 50 500"
          "fanout_chain4|perf_fanout|chain 2 50 500" "msgcore|msgcore_bench|1" "msgstore|msgstore_bench|64" )
fi
run_one() {   # side case run
  local side="$1" c="$2" r="$3"
  local tag="${c%%|*}" rest="${c#*|}"; local exe="${rest%%|*}" args="${rest#*|}"
  local bin; bin="$(bench_path "$side" "$exe")"
  local log; log="$OUT/$side/${tag}_$(printf '%02d' "$r").log"
  local commit; [ "$side" = old ] && commit="$L_OLD" || commit="$L_NEW"
  ( cd "$(dirname "$bin")" && MSCS_COMMIT="$commit" timeout 1800 taskset -c "$CPUS" nice -n -5 "$bin" $args ) > "$log" 2>&1 \
    || { local rc=$?; echo "RESULT FAIL (exit $rc)" >> "$log"; }
  printf '%-4s %-14s run %2d\n' "$side" "$tag" "$r"
}
step "runs: $RUNS per side, interleaved, cpus $CPUS"
for (( r = 1; r <= RUNS; r++ )); do
  if (( r % 2 )); then order="old new"; else order="new old"; fi    # alternate who goes first
  for c in "${CASES[@]}"; do for s in $order; do run_one "$s" "$c" "$r"; done; done
done

# ------------------------------------------------------------------ compare
step "compare"
python3 "$HERE/compare.py" "$OUT" --md "$OUT/results.md" --csv "$OUT/results.csv" || true
echo "results: $OUT/results.md"

# ------------------------------------------------------------------ TSan (new side)
#  "A faster container that races is not a result" (the plan). The new side
#  only: the old side's races, if any, are the baseline's.
if [ "$TSAN" = 1 ]; then
  step "TSan, new side"
  T="$WORK/build-new-tsan"
  if [ "$BUILD" = 1 ]; then build new linux-gcc-tsan "$T"; fi
  b="$(find "$T" -type f -name mfcstd_bench -perm -u+x | head -1)"
  ( cd "$(dirname "$b")" && BENCH_QUICK=1 BENCH_REPS=2 TSAN_OPTIONS="halt_on_error=0 second_deadlock_stack=1" \
      timeout 1800 "$b" ) > "$OUT/tsan_mfcstd_bench.log" 2>&1 || true
  n=$(grep -c "WARNING: ThreadSanitizer" "$OUT/tsan_mfcstd_bench.log" || true)
  echo "TSan reports in mfcstd_bench (new side): $n   ($OUT/tsan_mfcstd_bench.log)"
fi
