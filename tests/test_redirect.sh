#!/bin/bash
set -e

echo "Test: output redirection"
echo 'echo abc > out.txt' | ./minishell
grep -q "abc" out.txt || { echo "❌ redirection failed"; exit 1; }

rm -f out.txt
echo "✅ Redirect tests passed"
