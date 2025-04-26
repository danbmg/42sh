/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** builtin.c
*/

#include "../include/mysh.h"

static int contain_alphanumerical(char *str)
{
    int len = my_strlen(str);
    int i = 0;

    for (i = 0; i < len; i++) {
        if (!((str[i] >= 48 && str[i] <= 57) ||
            (str[i] >= 97 && str[i] <= 122) || (str[i] >= 65 && str[i] <= 90)))
            return (0);
    }
    return (1);
}

static int print_env(char ***env)
{
    int i = 0;

    while ((*env)[i] != NULL) {
        my_putstr((*env)[i]);
        my_putchar('\n');
        i++;
    }
    return (0);
}

static int modif_env_line(char **args, char **env, int i)
{
    int global_len = my_strlen(args[1]) + my_strlen(args[2]) + 2;
    char *new_line = malloc(sizeof(char) * (global_len));

    if (new_line == NULL) {
        my_perror("Error: malloc failed in modif_env_line\n");
        return (84);
    }
    my_strcpy(new_line, args[1]);
    my_strcat(new_line, "=");
    my_strcat(new_line, args[2]);
    free(env[i]);
    env[i] = new_line;
    return (0);
}

char **alloc_str_array_plus_n(char **env, int n)
{
    int i;
    int size_env = get_env_size(env);
    char **new_env = malloc(sizeof(char *) * (size_env + 1 + n));

    if (new_env == NULL) {
        my_perror("Error: malloc failed in alloc_str_array...\n");
        return (NULL);
    }
    new_env[size_env + n] = NULL;
    return (new_env);
}

static char **cpy_env(char **new_env, char **old_env)
{
    int i = 0;

    while (old_env[i] != NULL) {
        new_env[i] = malloc(sizeof(char) * (my_strlen(old_env[i]) + 1));
        if (new_env[i] == NULL) {
            my_perror("Error: malloc in cpy_env failed\n");
            return (NULL);
        }
        my_strcpy(new_env[i], old_env[i]);
        i++;
    }
    return (new_env);
}

static int add_env_line(char **args, char ***env)
{
    char **temp_env = *env;
    int size_env = get_env_size(*env);
    int total_len = my_strlen(args[1]) + my_strlen(args[2]) + 2;
    char **new_env = alloc_str_array_plus_n(*env, 1);

    new_env = cpy_env(new_env, *env);
    new_env[size_env] = malloc(sizeof(char) * total_len);
    if (new_env[size_env] == NULL) {
        my_perror("Error: malloc in add_env_line failed\n");
        return (84);
    }
    my_strcpy(new_env[size_env], args[1]);
    my_strcat(new_env[size_env], "=");
    my_strcat(new_env[size_env], args[2]);
    *env = new_env;
    free_env(temp_env);
    return (0);
}

static int get_env_line(char **args, char ***env)
{
    int i = 0;

    if (contain_alphanumerical(args[1]) == 0) {
        my_printf("setenv: Variable name must ");
        my_printf("contain alphanumeric characters.\n");
        return (84);
    }
    while ((*env)[i] != NULL) {
        if (my_strncmp(args[1], (*env)[i], my_strlen(args[1])) == 0 &&
        (*env)[i][my_strlen(args[1])] == '=')
            return (modif_env_line(args, *env, i));
        i++;
    }
    if ((*env)[i] == NULL)
        add_env_line(args, env);
    return (0);
}

int builtin_setenv(char *cmd_line, char ***env)
{
    char *token;
    char *args[3];
    int i = 0;

    token = strtok(cmd_line, " \t\n");
    while (token != NULL && i < 3) {
        args[i] = token;
        token = strtok(NULL, " \t\n");
        i++;
    }
    if (i == 1)
        return (print_env(env));
    if (i != 3 && i != 2) {
        my_perror("Error: setenv invalid number of args\n");
        return (1);
    }
    if (i == 2)
        args[2] = "\0";
    return (get_env_line(args, env));
}

int builtin_cd(char *path, char ***env)
{
    static char old_pwd[1024];
    char temp_pwd[1024];
    int x;

    if (my_strlen(path) == 4 && path[3] == '-') {
        getcwd(temp_pwd, 1024);
        chdir(old_pwd);
        my_printf("%s\n", old_pwd);
        my_strcpy(old_pwd, temp_pwd);
        return (0);
    }
    if (my_strlen(path) >= 3) {
        getcwd(old_pwd, 1024);
        x = chdir(path + 3);
        if (x != 0) {
            my_printf("%s: Not a directory.\n", path + 3);
            return (1);
        }
        return (0);
    }
}

int is_builtin(char **args, data_t *data)
{
    if (my_strcmp(args[0], "exit") == 0) {
        data->exit = 1;
        return (1);
    }
    if (my_strcmp(args[0], "cd") == 0) {
        builtin_cd(data->line, &data->my_env);
        return (1);
    }
    if (my_strcmp(args[0], "setenv") == 0) {
        if (builtin_setenv(data->line, &data->my_env) == 84)
            return (84);
        return (1);
    }
    if (my_strcmp(args[0], "unsetenv") == 0) {
        builtin_unsetenv(data->line, &data->my_env);
        return (1);
    }
    return (is_local(args, data));
}
