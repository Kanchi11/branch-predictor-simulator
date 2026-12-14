#!/usr/bin/env bash
# Builds the simulator and checks it against every reference run in validation/.
set -e
cd "$(dirname "$0")"
make -s
for t in traces/*.gz; do [ -f "${t%.gz}" ] || gunzip -k "$t"; done
mkdir -p test_out
pass=0; fail=0
for ref in validation/*.txt; do
  name=$(basename "$ref")
  args=$(sed -n 2p "$ref" | sed 's|^ *./sim ||')
  (cd traces && ../sim $args) | sed "s|\.\./sim|./sim|" > "test_out/$name"
  if diff -iwB "$ref" "test_out/$name" > /dev/null; then echo "PASS  $name  ($args)"; pass=$((pass+1));
  else echo "FAIL  $name  ($args)"; fail=$((fail+1)); fi
done
echo "$pass passed, $fail failed"; [ $fail -eq 0 ]
