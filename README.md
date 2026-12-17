*This project has been created as part of the 42 curriculum by zhwu, bkaras-g.*

# Minishell

## Description

Minishell is a small Unix shell written in C, modelled on Bash. It reads a command line, understands it, and runs it with its own processes, pipes and redirections. The goal is to learn how a shell works from the inside: parsing, processes, file descriptors and signals.

**Main features**

- **Commands:** finds programs through `PATH`, or with a relative or absolute path
- **Pipes and redirections:** `|`, `<`, `>`, `>>` and here-documents (`<<`)
- **Logical operators:** `&&` and `||`, with parentheses to set priorities (bonus part)
- **Expansions:** environment variables and `$?`, with the rules of single and double quotes
- **Builtins:** `echo -n`, `cd`, `pwd`, `export`, `unset`, `env` and `exit`
- **Interactive use:** command history, and the same reactions as Bash to `Ctrl-C`, `Ctrl-D` and `Ctrl-\`

### How it works

```
command line → lexer → syntax check → parser → expander → execution
```

| Step | Folder | What it does |
|---|---|---|
| Lexer | `src/lexer` | Cuts the line into tokens: words, pipes, redirections, operators and parentheses |
| Parser | `src/parser` | Checks the syntax, reads the here-documents and builds a binary tree of operators and commands |
| Expander | `src/exec` | Replaces the variables and removes the quotes, just before a command runs |
| Execution | `src/exec` | Walks through the tree, creates the processes, connects the pipes and collects the exit codes |
| Builtins | `src/builtins` | The commands that the shell runs itself |
| Signals | `src/signals` | Sets a different behaviour for the prompt, the running commands and the child processes |

The tree makes priorities simple. In `false || echo a && echo b`, each operator is a node, and the shell decides whether to run the right side from the exit code of the left side.

## Instructions

You need Linux, a C compiler, `make` and the Readline library (`libreadline-dev` on Debian and Ubuntu).

```bash
git clone https://github.com/Victoriaaaaaa2/Minishell.git
cd Minishell
make
./minishell
```

`make clean` removes the object files, `make fclean` also removes the program, and `make re` rebuilds everything.

### Examples

```console
shell-sur-Marne> cat < Makefile | grep NAME | wc -l
6
shell-sur-Marne> false || echo "or works" && echo and
or works
and
shell-sur-Marne> export A=42
shell-sur-Marne> echo $A "[$A]" '$A'
42 [42] $A
shell-sur-Marne> cat << EOF | cat -e
> A is $A
> EOF
A is 42$
shell-sur-Marne> exit
```

### Known limits

- Wildcards (`*`), `;` and `cd -` are not supported.
- A group in parentheses cannot be piped or redirected as a whole: in `(echo a && echo b) | cat`, only the output of the last command goes through the pipe.

## Team

Two people built this project, with a branch and a pull request for each change. According to the Git history:

- **[zhwu](https://github.com/Victoriaaaaaa2):** most of the builtins and of the expander
- **[bkaras-g](https://github.com/Komorebi-32):** most of the syntax check, the parser and the syntax tree
- **Both:** the lexer, the execution of commands and pipes, the signals and the memory clean-up

## Resources

- [Bash reference manual](https://www.gnu.org/software/bash/manual/bash.html)
- [Shell Command Language, POSIX standard](https://pubs.opengroup.org/onlinepubs/9699919799/utilities/V3_chap02.html)
- [GNU Readline library](https://tiswww.case.edu/php/chet/readline/rltop.html)
- Michael Kerrisk, [*The Linux Programming Interface*](https://man7.org/tlpi/)
- Linux manual pages: [`fork`](https://man7.org/linux/man-pages/man2/fork.2.html), [`execve`](https://man7.org/linux/man-pages/man2/execve.2.html), [`pipe`](https://man7.org/linux/man-pages/man2/pipe.2.html), [`dup2`](https://man7.org/linux/man-pages/man2/dup.2.html), [`sigaction`](https://man7.org/linux/man-pages/man2/sigaction.2.html)

### How AI was used

- AI was used as a teaching assistant. The code was not generated with AI.
- This README was drafted with Claude (Anthropic) from the source code.
