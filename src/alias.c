/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** alias.c
*/

#include "../include/mysh.h"


static int find_and_delete_alias(alias_t **alias_list, char *target)
{
    alias_t *curr = *alias_list;
    alias_t *prev = NULL;

    while (curr != NULL) {
        if (strcmp(curr->name, target) == 0) {
            remove_alias(alias_list, curr, prev);
            return 0;
        }
        prev = curr;
        curr = curr->next;
    }
    return 84;
}

int delete_alias(alias_t **alias_list, int i, char **args)
{
    if (handle_too_few_arguments(args, i) == 84)
        return 84;
    return find_and_delete_alias(alias_list, args[i + 1]);
}

char *check_alias_list(alias_t **alias_list, char **args, int i)
{
    alias_t *curr = *alias_list;

    if (curr == NULL)
        return NULL;
    while (curr != NULL) {
        if (curr->name && strcmp(curr->name, args[i]) == 0) {
            return curr->command;
        }
        curr = curr->next;
    }
    return NULL;
}

char **merge_args(char **alias_args, char **original_args, int alias_index)
{
    int alias_len = get_array_length(alias_args);
    int original_len = get_array_length(original_args);
    int extra_len = original_len - alias_index - 1;
    char **result = malloc(sizeof(char *) * (alias_len + extra_len + 1));
    int i = 0;

    for (; i < alias_len; i++)
        result[i] = strdup(alias_args[i]);
    for (int j = alias_index + 1; original_args[j] != NULL; j++) {
        result[i] = strdup(original_args[j]);
        i++;
    }
    result[i] = NULL;
    return result;
}

static int is_alias_command(char *arg)
{
    return (strcmp(arg, "alias") == 0);
}

static int is_unalias_command(char *arg)
{
    return (strcmp(arg, "unalias") == 0);
}

static char **handle_pipe_in_alias(char **alias_args, char **args)
{
    char full_line[1024] = "";

    for (int x = 0; alias_args[x]; x++) {
        strcat(full_line, alias_args[x]);
        strcat(full_line, " ");
    }
    for (int x = 1; args[x]; x++) {
        strcat(full_line, args[x]);
        strcat(full_line, " ");
    }
    return tokenize_str(full_line);
}

static int alias_contains_pipe(char **alias_args)
{
    for (int k = 0; alias_args[k]; k++) {
        if (strcmp(alias_args[k], "|") == 0)
            return 1;
    }
    return 0;
}

char **has_alias(char **args, data_t *data)
{
    char *alias_cmd;
    char **alias_args;

    if (!args || !args[0])
        return args;
    if (is_alias_command(args[0])) {
        add_alias(&data->alias_list, 0, args);
        return NULL;
    }
    if (is_unalias_command(args[0])) {
        delete_alias(&data->alias_list, 0, args);
        return NULL;
    }
    alias_cmd = check_alias_list(&data->alias_list, args, 0);
    if (!alias_cmd)
        return args;
    alias_args = tokenize_str(alias_cmd);
    if (alias_contains_pipe(alias_args))
        return handle_pipe_in_alias(alias_args, args);
    return merge_args(alias_args, args, 0);
}
