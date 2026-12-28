#!/bin/sh
# Checks for problem 1019. Exit code 0 only if everything passes. Needs Python 3 and a C compiler; PYTHON=... and CC=...
# select them. The proofs do not depend on these checks.
cd "$(dirname "$0")" || exit 1
PY=${PYTHON:-python3}
CC=${CC:-cc}
mkdir -p logs build
rm -f logs/run.log
fail() { echo "FAILED: $1"; exit 1; }
run() {
  "$PY" -I -c 'import subprocess, sys
try:
    sys.exit(subprocess.run(sys.argv[1:], timeout=600).returncode)
except subprocess.TimeoutExpired:
    print("time limit"); sys.exit(9)' "$@" > build/out.txt 2>&1
}
step() {
  name=$1; text=$2; shift 2
  run "$@"; rc=$?
  cat build/out.txt; cat build/out.txt >> logs/run.log
  [ $rc -eq 0 ] || fail "$name (exit code $rc)"
  grep -q "$text" build/out.txt || fail "$name: expected text not found: $text"
}
# a control must end with exit code 3 and the expected text
control() {
  name=$1; text=$2; shift 2
  run "$@"; rc=$?
  if [ $rc -ne 3 ] || ! grep -q "$text" build/out.txt; then cat build/out.txt; fail "control $name (exit code $rc)"; fi
  echo "control $name: rejected" | tee -a logs/run.log
}
$CC -O2 -o build/least src/least.c || fail "compile least.c"
step "triangulations" "10 vertices: 233" "$PY" -B src/triangulations.py 10 build/tri10
awk '$1 <= 8' build/tri10 > build/tri8
step "two kinds of copies" "58 copies" "$PY" -B src/check_copies.py
# all labelled graphs with T(n) edges
step "n=4" "least number 1, " ./build/least build/tri10 all 4 6
step "n=5" "least number 3, " ./build/least build/tri10 all 5 9
step "n=6" "least number 1, " ./build/least build/tri10 all 6 12
step "n=7" "least number 3, " ./build/least build/tri10 all 7 16
step "n=8" "least number 3, " ./build/least build/tri10 all 8 20
# Section 2
for n in 5 6 7 8 9 10; do step "example n=$n" "copies, formula" ./build/least build/tri10 ex $n; done
# the same with the second counter, which has no limit on the size of the subgraphs
$CC -O2 -o build/spheres src/spheres.c || fail "compile spheres.c"
step "second counter, n=6" "least number 1, attained 15 times" ./build/spheres all 6 12
step "second counter, n=7" "least number 3, attained 105 times" ./build/spheres all 7 16
for n in 5 6 7 8 9 10 11 12 13 14 15 16; do step "second counter, example n=$n" "copies, formula" ./build/spheres ex $n; done
# Theorem 2 for every way to add the edges: 9 = 3*3 pairs of perfect matchings for K_{4,4}, 225 = 15*15 for K_{6,6}
step "Theorem 2, K_{4,4}" "least number 4, attained 9 times, equality with ab/4 9 times" ./build/spheres thm2 4 4
step "Theorem 2, K_{5,4}" "least number 6, .* equality with ab/4 0 times" ./build/spheres thm2 5 4
step "Theorem 2, K_{5,5}" "least number 8, .* equality with ab/4 0 times" ./build/spheres thm2 5 5
step "Theorem 2, K_{6,5}" "least number 10, .* equality with ab/4 0 times" ./build/spheres thm2 6 5
step "Theorem 2, K_{6,6}" "least number 9, attained 225 times, equality with ab/4 225 times" ./build/spheres thm2 6 6
step "Theorem 2, K_{7,5}" "least number 10, .* equality with ab/4 0 times" ./build/spheres thm2 7 5
step "Theorem 2, K_{4,4}, first counter" "least number 4, attained 9 times" ./build/least build/tri10 join 4 4 4
# Lemma 1 on random graphs
for n in 8 9 10 11 12 13 14; do step "Lemma 1, n=$n" "forest lemma: n=$n" ./build/least build/tri8 forest $n 1 3000; done
# Lemma 2 (set systems); inequality (15) and the count of Case III, Step 4, with one special vertex and no missing pair
step "Lemma 2" "families of 4 pairs" "$PY" -B src/check_sets.py
for n in 8 9 10; do step "one special vertex, n=$n" "one special vertex: n=$n" ./build/least build/tri10 star $n 1 2000; done
for n in 8 9 10; do step "count of Step 4, n=$n" "any number of edges: n=$n" ./build/least build/tri10 free $n 1 4000; done
control "one edge less, n=8" "least number 0" ./build/least build/tri10 all 8 19 1
control "Theorem 2 with one edge less" "least number 0" ./build/least build/tri10 join 4 4 3 1
control "Theorem 2 with (a+1)(b+1)/4 in place of ab/4" "Theorem 2 violated" ./build/spheres thm2 4 4 1
control "Theorem 2 without the condition a < 2b-2" "equality for another graph, K_{4,3}" ./build/spheres thm2 4 3
control "Lemma 1 with one edge less" "forest lemma violated" ./build/least build/tri8 forest 10 1 3000 1
control "Lemma 2 with min in place of max" "FAILED: Lemma 2" "$PY" -B src/check_sets.py --control
control "inequality (15) with one edge less" "inequality (15) violated" ./build/least build/tri10 star 10 1 2000 1
control "count of Step 4 with x_A >= 1 in place of x_A >= j_B+1" "Step 4 count too small" ./build/least build/tri10 free 10 1 4000 1
control "kind 2 with only one end joined" "edge not provided" "$PY" -B src/check_copies.py --control
echo "ALL CHECKS PASSED" | tee -a logs/run.log
