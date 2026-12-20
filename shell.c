#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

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
	extern char **environ;
	char *args[2];
	int status;
	int exit_status = 0;

	(void)argc;

	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(1, "#cisfun$ ", 9);

		if (getline(&line, &len, stdin) == -1)
			break;

		length = strlen(line);

		if (length > 0 && line[length - 1] == '\n')
			line[length - 1] = '\0';

		if (line[0] == '\0')
			continue;

		args[0] = strtok(line, " \t\n");

		if (args[0] == NULL)
			continue;

		args[1] = NULL;

		pid = fork();

		if (pid == -1)
		{
			perror("fork");
			exit_status = 1;
		}
		else if (pid == 0)
		{
			execve(args[0], args, environ);
			perror(argv[0]);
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
	}
	free(line);	
	return (exit_status);
}

