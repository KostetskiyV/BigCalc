#!/bin/bash
cd "$(dirname "$(readlink -f "$0")")" || exit
pos_tests=$(find ../data -name "pos_*_in.txt" | wc -l)
neg_tests=$(find ../data -name "neg_*_in.txt" | wc -l)
tests_failed=0
for ((i=1; i <= pos_tests; i++))
do
    path="../data/"
    if [ $i -lt 10 ]; then
        testnum="0$i"
    else
        testnum="$i"
    fi
    pos_test_in="$path""pos_$testnum""_in.txt"
    pos_test_out="$path""pos_$testnum""_out.txt"
    if ! ./pos_case.sh $pos_test_in $pos_test_out ; then
        tests_failed=$((tests_failed+1))
        echo "pos_$testnum - FAIL"
    fi
done
for ((i=1; i <= neg_tests; i++))
do
    path="../data/"
    if [ $i -lt 10 ]; then
        testnum="0$i"
    else
        testnum="$i"
    fi
    neg_test_in="$path""neg_$testnum""_in.txt"

    if ! ./neg_case.sh $neg_test_in ; then
        tests_failed=$((tests_failed+1))
        echo "neg_$testnum - FAIL"
    fi
done
if [ $tests_failed -eq 0 ]; then
    echo "All tests completed"
    exit 0
else
    sum_tests=$((pos_tests + neg_tests))
    echo "$tests_failed""/""$sum_tests failed"
    exit 1
fi
