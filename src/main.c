/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** main.c
*/

#include "../include/mysh.h"

void free_env(char **env)
{
    int i = 0;

    if (env == NULL)
        return;
    while (env[i] != NULL) {
        free(env[i]);
        i++;
    }
    free(env);
}

static void free_alias_list(alias_t *alias_list)
{
    alias_t *tmp;

    while (alias_list != NULL) {
        tmp = alias_list;
        alias_list = alias_list->next;
        free(tmp->name);
        free(tmp->command);
        free(tmp);
    }
}

void free_env_on_fail(char **new_env, int i)
{
    while (i >= 0) {
        free(new_env[i]);
        i--;
    }
}

static void free_history(history_t *history)
{
    history_t *tmp;

    while (history) {
        tmp = history->next;
        free(history->command);
        free(history);
        history = tmp;
    }
}

int get_env_size(char **env)
{
    int i = 0;

    while (env[i] != NULL) {
        i++;
    }
    return (i);
}

static char **make_my_env(char **env)
{
    int size_env = get_env_size(env);
    char **new_env = malloc(sizeof(char *) * (size_env + 1));

    if (new_env == NULL) {
        perror("Error: malloc in make_my_env failed");
        return (NULL);
    }
    for (int i = 0; i < size_env; i++) {
        new_env[i] = malloc(sizeof(char) * (my_strlen(env[i]) + 1));
        if (new_env[i] == NULL) {
            perror("Error: malloc failed");
            free_env_on_fail(new_env, i);
            free(new_env);
            return (NULL);
        }
        my_strcpy(new_env[i], env[i]);
    }
    new_env[size_env] = NULL;
    return (new_env);
}

static data_t *init_struct(char **env)
{
    data_t *new_data = malloc(sizeof(data_t));

    if (new_data == NULL) {
        perror("malloc in init_struct failed");
        return (NULL);
    }
    new_data->my_env = make_my_env(env);
    if (new_data->my_env == NULL) {
        free(new_data);
        return NULL;
    }
    new_data->alias_list = NULL;
    new_data->nb_command = 0;
    new_data->exit = 0;
    new_data->line = NULL;
    new_data->status = 0;
    new_data->status_pipe1 = 0;
    new_data->status_pipe2 = 0;
    return (new_data);
}

int main(int ac, char **av, char **env)
{
    int return_val;
    data_t *data = init_struct(env);

    if (data == NULL)
        return (84);
    return_val = shell_loop(data);
    free_env(data->my_env);
    if (return_val == 0)
        return (data->status / 256);
    free_history(data->history);
    free_alias_list(data->alias_list);
    free_env(data->my_env);
    free_struct(data);
    free(data);
    if (return_val == 139)
        my_printf("Segmentation fault (core dumped)\n");
    return (return_val);
}
