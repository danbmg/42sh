/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell1-raphael.agramunt
** File description:
** unsetenv.c
*/

#include "../include/mysh.h"

static int alloc_line_env(char **new_env, char **env, int i, int j)
{
    if (env[i] == NULL)
        return (84);
    new_env[j] = malloc(sizeof(char) * (my_strlen(env[i]) + 1));
    if (new_env[j] == NULL) {
        my_perror("Error: malloc failed in alloc_line_env\n");
        return (84);
    }
    return (0);
}

static int copy_env_entry(char **new_env, char **old_env, int i, int j)
{
    if (alloc_line_env(new_env, old_env, i, j) == 84)
        return (84);
    my_strcpy(new_env[j], old_env[i]);
    return (0);
}

static char **cpy_env_but_n(char **new_env, char **old_env, int n)
{
    int i = 0;
    int j = 0;

    while (old_env[i] != NULL) {
        if (i == n) {
            i++;
            continue;
        }
        if (copy_env_entry(new_env, old_env, i, j) == 84)
            return (NULL);
        j++;
        i++;
    }
    new_env[j] = NULL;
    return (new_env);
}

static int adapt_env(char **args, char ***env, int n)
{
    int size_env = get_env_size(*env);
    char **temp_env = *env;
    char **new_env = alloc_str_array_plus_n(*env, -1);

    if (new_env == NULL) {
        my_perror("Error: malloc failed in adapt_env\n");
        return (84);
    }
    if (cpy_env_but_n(new_env, *env, n) == NULL)
        return (84);
    new_env[size_env - 1] = NULL;
    *env = new_env;
    free_env(temp_env);
    return (0);
}

static int get_line_nb(char **args, char ***env)
{
    int i = 0;

    while ((*env)[i] != NULL) {
        if (my_strncmp(args[1], (*env)[i], my_strlen(args[1])) == 0 &&
            (*env)[i][my_strlen(args[1])] == '=') {
            return adapt_env(args, env, i);
        }
        i++;
    }
    return (0);
}

int builtin_unsetenv(char *cmd_line, char ***env)
{
    char *token;
    char *args[2];
    int i = 0;

    if (cmd_line == NULL) {
        my_perror("Error: NULL command in unsetenv\n");
        return (1);
    }
    token = strtok(cmd_line, " \t\n");
    while (token != NULL && i < 2) {
        args[i] = token;
        token = strtok(NULL, " \t\n");
        i++;
    }
    if (i != 2) {
        my_perror("Error: unsetenv invalid number of args\n");
        return (1);
    }
    return (get_line_nb(args, env));
}
