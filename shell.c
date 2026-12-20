#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

/**
 * main - Entry point
 *
 * Return: Always 0
 */
int main(void)
{
	char *line = NULL;
	size_t len = 0;
	size_t length;
	pid_t pid;
	extern char **environ;
	char *args[2];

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

		args[0] = line;
		args[1] = NULL;

		pid = fork();

		if (pid == -1)
		{
			perror("fork");
		}
		else if (pid == 0)
		{
			execve(line, args, environ);
			perror("./hsh");
			free(line);
			exit(127);
		}
		else
		{
			wait(NULL);
		}	
	}
	free(line);	
	return (0);
}

