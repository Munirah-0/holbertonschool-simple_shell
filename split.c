#include "shell.h"

/**
 * split_line - splits a line into words
 * @line: the line read from the user
 * @args: array to fill with the words, ending with NULL
 *
 * Return: number of words, or 0 if the line is empty
 */
int split_line(char *line, char **args)
{
	int i = 0;

	args[i] = strtok(line, " \t\n");
	while (args[i] != NULL && i < 98)
	{
		i++;
		args[i] = strtok(NULL, " \t\n");
	}
	args[i + 1] = NULL;
	return (i);
}
