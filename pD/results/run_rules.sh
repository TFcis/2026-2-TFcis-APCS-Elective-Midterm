#!/bin/bash
# 對每筆測資用 results/ana_rules.cpp 算出各種「多解挑選規則」的答案，結果存到 results/rules_dist.log
# 用法（WSL，於 pD/）：bash results/run_rules.sh
cd "$(dirname "$0")/.."
rm -f results/rules_dist.log
for f in $(ls tests/*.in | sort); do
	b=$(basename "$f" .in)
	echo "$b $(tps crun results/ana_rules.cpp < "$f" 2>/dev/null | tail -1)" >> results/rules_dist.log
done
wc -l results/rules_dist.log
