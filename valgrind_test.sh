#!/bin/bash
echo "echo hello | cat" | timeout 5 valgrind --suppressions=./_dev_tools/.ignore_rl_leaks.supp --leak-check=full --show-leak-kinds=all --track-fds=yes ./minishell
