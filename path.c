#include "shell.h"

/**
 * _getenv - gets the value of an environment variable
 * @name: variable name
 *
 * Return: pointer to the value, or NULL
 */
char *_getenv(char *name)
{
	int i;
	int len = strlen(name);

	for (i = 0; environ[i] != NULL; i++)
	{
		if (strncmp(environ[i], name, len) == 0 && environ[i][len] == '=')
			return (environ[i] + len + 1);
	}
	return (NULL);
}

/**
 * build_path - joins a directory and a command, and checks it exists
 * @dir: the directory
 * @cmd: the command name
 *
 * Return: full path if the file exists, or NULL
 */
char *build_path(char *dir, char *cmd)
{
	char *full_path;
	struct stat st;

	full_path = malloc(strlen(dir) + strlen(cmd) + 2);
	if (full_path == NULL)
		return (NULL);
	strcpy(full_path, dir);
	strcat(full_path, "/");
	strcat(full_path, cmd);
	if (stat(full_path, &st) == 0)
		return (full_path);
	free(full_path);
	return (NULL);
}

/**
 * find_path - finds the full path of a command
 * @cmd: the command name
 *
 * Return: full path, or NULL if not found
 */
char *find_path(char *cmd)
{
	char *path_value;
	char *path_copy;
	char *dir;
	char *full_path;
	struct stat st;

	if (strchr(cmd, '/') != NULL)
	{
		if (stat(cmd, &st) == 0)
			return (strdup(cmd));
		return (NULL);
	}
	path_value = _getenv("PATH");
	if (path_value == NULL)
		return (NULL);
	path_copy = strdup(path_value);
	if (path_copy == NULL)
		return (NULL);
	dir = strtok(path_copy, ":");
	while (dir != NULL)
	{
		full_path = build_path(dir, cmd);
		if (full_path != NULL)
		{
			free(path_copy);
			return (full_path);
		}
		dir = strtok(NULL, ":");
	}
	free(path_copy);
	return (NULL);
}
