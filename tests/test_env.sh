#!/bin/bash
set -e

echo "Test: export and expand"
output=$(echo 'export FOO=bar; echo $FOO' | ./minishell)
[ "$output" = "bar" ] || { echo "❌ env expansion failed"; exit 1; }

echo "✅ Env tests passed"
