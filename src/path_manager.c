/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** path_manager.c
*/

#include "../include/mysh.h"

static int is_absolute_or_relative(char *command)
{
    return (my_strncmp(command, "/", 1) == 0 ||
        my_strncmp(command, "./", 2) == 0);
}

static char *get_path_env(char **env)
{
    for (int i = 0; env[i] != NULL; i++) {
        if (my_strncmp(env[i], "PATH=", 5) == 0)
            return env[i] + 5;
    }
    return NULL;
}

static char *build_full_path(char *dir, char *command)
{
    int path_len = my_strlen(dir);
    int cmd_len = my_strlen(command);
    char *full_path = malloc(sizeof(char) * (path_len + cmd_len + 2));

    if (!full_path)
        return NULL;
    my_strcpy(full_path, dir);
    my_strcat(full_path, "/");
    my_strcat(full_path, command);
    return full_path;
}

static char *search_executable(char *path_env, char *command)
{
    char *token = strtok(path_env, ":");
    char *full_path;

    while (token != NULL) {
        full_path = build_full_path(token, command);
        if (full_path && access(full_path, X_OK) == 0)
            return full_path;
        free(full_path);
        token = strtok(NULL, ":");
    }
    return NULL;
}

char *construct_path(char *command, char **env)
{
    char *path_env;

    if (is_absolute_or_relative(command))
        return (access(command, X_OK) == 0) ? command : NULL;
    path_env = get_path_env(env);
    if (!path_env)
        return NULL;
    return search_executable(path_env, command);
}
