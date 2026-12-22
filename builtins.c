#include "shell.h"

/**
 * print_env - prints the current environment, one variable per line
 */
void print_env(void)
{
	int i;

	for (i = 0; environ[i] != NULL; i++)
		printf("%s\n", environ[i]);
	fflush(stdout);
}

/**
 * handle_builtin - runs a built-in command if args[0] is one
 * @args: the command and its arguments
 * @exit_status: status of the last command, updated by env
 *
 * Return: -1 for exit, 1 if a built-in ran, 0 if it is not a built-in
 */
int handle_builtin(char **args, int *exit_status)
{
	if (strcmp(args[0], "exit") == 0)
		return (-1);
	if (strcmp(args[0], "env") == 0)
	{
		print_env();
		*exit_status = 0;
		return (1);
	}
	return (0);
}
