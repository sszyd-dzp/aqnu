#!/usr/bin/env sh
set -eu
rm -f library.dat
make clean
make
printf '1\n1\nC Programming\nK&R\nC basics\n1\n2\nData Structures\nWeiss\nLists and trees\n2\n1\n7\n1\n4\n11\n0\n' | ./build/library > build/smoke_output.txt
grep -q '添加成功' build/smoke_output.txt
grep -q '借阅成功' build/smoke_output.txt
grep -q '保存成功' build/smoke_output.txt
echo 'SMOKE TEST PASS'
