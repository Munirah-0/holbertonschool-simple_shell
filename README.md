# Simple Shell

## Description

This project is about creating a simple UNIX command line interpreter (shell) using the C programming language.

The shell allows users to execute commands and interact with the operating system.

## Learning Objectives

- How does a shell work
- What is a pid and a ppid
- How to manipulate the environment of the current process
- What is the difference between a function and a system call
- How to create processes
- What are the three prototypes of main
- How does the shell use the PATH to find the programs
- How to execute another program with the execve system call
- How to suspend the execution of a process until one of its children terminates
- What is EOF / "end-of-file"

## Requirements

- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Betty style (`betty-style.pl`, `betty-doc.pl`)
- No memory leaks
- No more than 5 functions per file
- All prototypes in `shell.h`, with an include guard
- Same output and error output as `/bin/sh`, with the program name taken from `argv[0]`

## Features

- Displays a prompt (`#cisfun$ `) in interactive mode, and no prompt in non-interactive mode
- Runs commands with their arguments
- Finds commands using the `PATH` environment variable
- Does not call `fork` if the command does not exist
- Prints `./hsh: <line>: <command>: not found` and exits with status `127` when a command is not found
- Handles end of file (`Ctrl+D`)
- Built-ins: `exit` exits the shell, `env` prints the environment

## Files

| File | Description | How it works |
|---|---|---|
| [`shell.h`](./shell.h) | Header file | Include guard, the includes, `extern char **environ` and the prototypes |
| [`shell.c`](./shell.c) | `main`: runs the shell loop | Prints the prompt, reads a line with `getline`, then calls the functions below in order |
| | `print_not_found`: prints the error of a missing command | Prints `name: line: command: not found` to `stderr` |
| [`execute.c`](./execute.c) | `run_command`: runs a command | `fork`, then `execve` in the child and `wait` in the parent; returns the exit status |
| [`split.c`](./split.c) | `split_line`: splits a line into words | Uses `strtok` with `" \t\n"`; returns the number of words, `0` for an empty line |
| [`path.c`](./path.c) | `_getenv`: returns the value of an environment variable | Loops on `environ` and matches `name=` |
| | `build_path`: joins a directory and a command | Allocates `dir/cmd` and checks it with `stat`; returns `NULL` if it does not exist |
| | `find_path`: returns the full path of a command | A command with `/` is checked as it is; otherwise each directory of a copy of `PATH` is tried; returns `NULL` if not found |
| [`builtins.c`](./builtins.c) | `handle_builtin`: runs `exit` and `env` | Returns `-1` for `exit`, `1` if a built-in ran, `0` otherwise |
| | `print_env`: prints the environment | Loops on `environ`, then `fflush` so the output keeps its order |
| [`man_1_simple_shell`](./man_1_simple_shell) | Manual page | Read it with `man ./man_1_simple_shell` |
| [`AUTHORS`](./AUTHORS) | Contributors | Everyone who contributed to the repository |

## Syntax

```c
#include <unistd.h>
pid_t fork(void);
int execve(const char *pathname, char *const argv[], char *const envp[]);

#include <sys/wait.h>
pid_t wait(int *status);

#include <sys/stat.h>
int stat(const char *pathname, struct stat *statbuf);
```

`fork` creates a child process, `execve` replaces the child with the program, `wait` makes the shell wait for the child, and `stat` returns `0` if a file exists.

## Compilation

To compile the shell, use:

```bash
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 *.c -o hsh
```

## Usage

Run the shell in interactive mode:

```bash
./hsh
```

The shell displays a prompt where the user can enter commands.

Run the shell in non-interactive mode:

```bash
echo "ls -l /tmp" | ./hsh
```

## Example

```bash
$ ./hsh
#cisfun$ /bin/ls
AUTHORS  README.md  hsh  man_1_simple_shell  path.c  shell.c  shell.h
#cisfun$ ls -l /tmp
#cisfun$ qwerty
./hsh: 3: qwerty: not found
#cisfun$ exit
```

```bash
$ echo "qwerty" | ./hsh
./hsh: 1: qwerty: not found
```

## Authors

See the AUTHORS file for the list of contributors.
