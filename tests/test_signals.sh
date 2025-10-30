#!/bin/bash
set -e

# 模拟 Ctrl-D
echo "Test: Ctrl-D exit"
echo -n "" | ./minishell > /dev/null
[ $? -eq 0 ] || { echo "❌ Ctrl-D exit failed"; exit 1; }

echo "✅ Signal tests passed"
