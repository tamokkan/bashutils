#!/bin/bash

TEST_TEMPLATE="__test__/test_template.txt"
TEST_TMP1="tmp1"
TEST_TMP2="tmp2"
Red='\033[0;31m'
Green='\033[0;32m'
Purple='\033[0;35m'
NC='\033[0m'

SUCCESS_COUNT=0
FAIL_COUNT=0

function fn1 {
	cat $1 $2 $3> $TEST_TMP1
	./s21_cat $1 $2 $3> $TEST_TMP2
	if diff $TEST_TMP1 $TEST_TMP2 -s;
	then
		echo "${Purple}Command: cat $1 $2 $3${NC}"
		echo "${Green}SUCCESS${NC}";
		SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
	else
		echo "${Purple}Command: cat $1 $2 $3${NC}"
		echo "${Red}FAIL${NC}";
		FAIL_COUNT=$((FAIL_COUNT + 1))
	fi
	rm $TEST_TMP1
	rm $TEST_TMP2
}

function fn2 {
	cat $1 $2 $3 $4> $TEST_TMP1
	./s21_cat $1 $2 $3 $4> $TEST_TMP2
	if diff $TEST_TMP1 $TEST_TMP2 -s;
	then
		echo "${Purple}Command: cat $1 $2 $3 $4${NC}"
		echo "${Green}SUCCESS${NC}";
		SUCCESS_COUNT=$((SUCCESS_COUNT + 1))
	else
		echo "${Purple}Command: cat $1 $2 $3 $4${NC}"
		echo "${Red}FAIL${NC}";
		FAIL_COUNT=$((FAIL_COUNT + 1))
	fi
	rm $TEST_TMP1
	rm $TEST_TMP2
}

# option testing array
options1=("-b" "-e" "-n" "-s" "-t")
options2=("" "b" "e" "n" "s" "t")
files1=("Makefile" "__test__/test_1_cat.txt" "__test__/test_2_cat.txt" "__test__/test_3_cat.txt" "__test__/test_4_cat.txt")
files2=("Makefile" "__test__/test_1_cat.txt" "__test__/test_2_cat.txt" "__test__/test_3_cat.txt" "__test__/test_4_cat.txt")

for ix in ${!options1[@]}
do
	for iy in ${!options2[@]}
	do
		for x in ${!files1[@]}
		do
			fn1 ${options1[$ix]}${options2[$iy]} ${files1[$x]}
		done
	done
done

for ix in ${!options1[@]}
do
	for iy in ${!options2[@]}
	do
		for x in ${!files1[@]}
		do
			for y in ${!files2[@]}
			do
				fn2 ${options1[$ix]}${options2[$iy]} ${files1[$x]} ${files2[$y]}
			done
		done
	done
done

echo "${Green}Success: $SUCCESS_COUNT${NC}"
echo "${Red}Fail: $FAIL_COUNT${NC}"