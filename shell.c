#include "shell.h"

/**
 * main - Entry point of the simple shell
 * @argc: Number of argument
 * @argv: Array of arguments
 * Return: Exit status of the last command
 */
int main(int argc, char *argv[])
{
	char *line = NULL;
	size_t len = 0;
	size_t length;
	pid_t pid;
	char *args[100];
	char *cmd_path;
	int status;
	int exit_status = 0;
	int i;
	unsigned int count = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(1, "#cisfun$ ", 9);

		if (getline(&line, &len, stdin) == -1)
			break;
		count++;

		length = strlen(line);

		if (length > 0 && line[length - 1] == '\n')
			line[length - 1] = '\0';

		if (line[0] == '\0')
			continue;

		i = 0;
		args[i] = strtok(line, " \t\n");

		if (args[0] == NULL)
			continue;

		while (args[i] != NULL && i < 98)
		{
			i++;
			args[i] = strtok(NULL, " \t\n");
		}
		args[i + 1] = NULL;

		if (strcmp(args[0], "exit") == 0)
			break;

		if (strcmp(args[0], "env") == 0)
		{
			for (i = 0; environ[i] != NULL; i++)
				printf("%s\n", environ[i]);
			fflush(stdout);
			exit_status = 0;
			continue;
		}

		cmd_path = find_path(args[0]);
		if (cmd_path == NULL)
		{
			fprintf(stderr, "%s: %u: %s: not found\n",
				argv[0], count, args[0]);
			exit_status = 127;
			continue;
		}

		pid = fork();

		if (pid == -1)
		{
			perror("fork");
			exit_status = 1;
		}
		else if (pid == 0)
		{
			execve(cmd_path, args, environ);
			perror(argv[0]);
			free(cmd_path);
			free(line);
			exit(127);
		}
		else
		{
			if (wait(&status) == -1)
			{
				perror("wait");
				exit_status = 1;
			}
			else if (WIFEXITED(status))
				exit_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				exit_status = 128 + WTERMSIG(status);
		}
		free(cmd_path);
	}
	free(line);
	return (exit_status);
}
