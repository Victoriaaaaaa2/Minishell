#!/bin/bash
set -e

echo "Test: basic echo"
output=$(echo 'echo hello' | ./minishell | grep hello | tail -n 1)
[ "$output" = "hello" ] || { echo "❌ echo failed (got '$output')"; exit 1; }

echo "✅ echo passed"

echo "Test: pwd"
pwd_output=$(echo 'pwd' | ./minishell | grep $(pwd) | tail -n 1)
[ "$pwd_output" = "$(pwd)" ] || { echo "❌ pwd failed"; exit 1; }

echo "✅ Basic tests passed"
