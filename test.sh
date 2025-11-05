#!/bin/bash

# Usage: ./compare_shells.sh tests.txt 12
# Runs the Nth *non-comment, non-empty* command in the test file
# and compares output of bash vs ./minishell

if [ "$#" -ne 2 ]; then
    echo "Usage: $0 <tests_file> <command_number>"
    exit 1
fi

tests_file="$1"
test_num="$2"

# Extract only non-empty, non-comment lines
mapfile -t commands < <(grep -vE '^\s*(#|//|;|$)' "$tests_file")

# Validate command index
if (( test_num < 1 || test_num > ${#commands[@]} )); then
    echo "Error: test number $test_num out of range (1–${#commands[@]})"
    exit 1
fi

cmd="${commands[$((test_num-1))]}"

echo "======================================="
echo "Test #$test_num:"
echo "$cmd"
echo "======================================="

input_file="test_input.txt"
echo > $input_file "$cmd"
echo >> $input_file "exit"

# --- Run with bash ---
echo -e "\n--- bash output ---"
bash_output=$(bash 2>&1 < $input_file)
bash_exit=$?
echo "$bash_output"
echo "[bash exit code: $bash_exit]"

# --- Run with minishell ---
echo -e "\n--- minishell output ---"
minishell_output=$(./minishell 2>&1 < $input_file)
minishell_exit=$?
echo "$minishell_output"
echo "[minishell exit code: $minishell_exit]"

echo "======================================="
