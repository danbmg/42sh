/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** add_alias.c
*/

#include "../include/mysh.h"

int get_array_length(char **array)
{
    int i = 0;

    while (array[i] != NULL)
        i++;
    return i;
}

int handle_too_few_arguments(char **args, int i)
{
    if (args[i + 1] == NULL) {
        printf("unalias: Too few arguments\n");
        return 84;
    }
    return 0;
}

void remove_alias(alias_t **alias_list, alias_t *curr, alias_t *prev)
{
    if (prev == NULL)
        *alias_list = curr->next;
    else
        prev->next = curr->next;
    free(curr->name);
    free(curr->command);
    free(curr);
}

int add_alias(alias_t **alias_list, int i, char **args)
{
    alias_t *new = malloc(sizeof(alias_t));

    if (args[i + 1] == NULL || args[i + 2] == NULL) {
        return 84;
    }
    if (!new)
    return 84;
    new->name = strdup(args[i + 1]);
    new->command = strdup(args[i +2]);
    if (!new->name || !new->command) {
        free(new->name);
        free(new->command);
        free(new);
        return 84;
    }
    new->next = *alias_list;
    *alias_list = new;
    return 0;
}
