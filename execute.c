#include "shell.h"

/**
 * run_command - forks, runs a command in the child and waits for it
 * @cmd_path: full path of the command
 * @args: the command and its arguments
 * @line: the line to free in the child if execve fails
 * @name: program name for error messages
 *
 * Return: exit status of the command
 */
int run_command(char *cmd_path, char **args, char *line, char *name)
{
	pid_t pid;
	int status;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return (1);
	}
	if (pid == 0)
	{
		execve(cmd_path, args, environ);
		perror(name);
		free(cmd_path);
		free(line);
		exit(127);
	}
	if (wait(&status) == -1)
	{
		perror("wait");
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	if (WIFSIGNALED(status))
		return (128 + WTERMSIG(status));
	return (0);
}
