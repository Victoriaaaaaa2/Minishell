#!/bin/bash
set -e

echo "Test: basic echo"
output=$(echo 'echo hello' | ./minishell)
[ "$output" = "hello" ] || { echo "❌ echo failed"; exit 1; }

echo "Test: pwd"
pwd_output=$(echo 'pwd' | ./minishell)
[ "$pwd_output" = "$(pwd)" ] || { echo "❌ pwd failed"; exit 1; }

echo "✅ Basic tests passed"
