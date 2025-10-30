#!/bin/bash
set -e

echo "Test: simple pipe"
output=$(echo 'echo hello | cat' | ./minishell)
[ "$output" = "hello" ] || { echo "❌ pipe failed"; exit 1; }

echo "✅ Pipe tests passed"
