#ifndef SHELL_H
#define SHELL_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

extern char **environ;

int split_line(char *line, char **args);
int run_command(char *cmd_path, char **args, char *line, char *name);
char *_getenv(char *name);
char *build_path(char *dir, char *cmd);
char *find_path(char *cmd);
void print_not_found(char *name, unsigned int count, char *cmd);
void print_env(void);
int handle_builtin(char **args, int *exit_status);

#endif
