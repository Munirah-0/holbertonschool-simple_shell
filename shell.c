#include "shell.h"

/**
 * print_not_found - prints the error for a command that does not exist
 * @name: program name (argv[0])
 * @count: line number
 * @cmd: the command
 */
void print_not_found(char *name, unsigned int count, char *cmd)
{
	fprintf(stderr, "%s: %u: %s: not found\n", name, count, cmd);
}

/**
 * main - Entry point of the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Exit status of the last command
 */
int main(int argc, char *argv[])
{
	char *line = NULL;
	size_t len = 0;
	char *args[100];
	char *cmd_path;
	int exit_status = 0;
	int builtin;
	unsigned int count = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(1, "#cisfun$ ", 9);
		if (getline(&line, &len, stdin) == -1)
			break;
		count++;
		if (split_line(line, args) == 0)
			continue;
		builtin = handle_builtin(args, &exit_status);
		if (builtin == -1)
			break;
		if (builtin == 1)
			continue;
		cmd_path = find_path(args[0]);
		if (cmd_path == NULL)
		{
			print_not_found(argv[0], count, args[0]);
			exit_status = 127;
			continue;
		}
		exit_status = run_command(cmd_path, args, line, argv[0]);
		free(cmd_path);
	}
	free(line);
	return (exit_status);
}
