/*
** EPITECH PROJECT, 2024
** set_unset.c
** File description:
** variable set and unset
*/

#include "../../include/mysh.h"

void free_local(local_t **my_local)
{
    local_t *temp_local = *my_local;

    while (temp_local != NULL) {
        temp_local = (*my_local)->next;
        free((*my_local)->name);
        free((*my_local)->value);
        free(*my_local);
    }
}

static int add_local(char *name, local_t **my_local, char *value)
{
    local_t *new = malloc(sizeof(local_t));

    if (new == NULL) {
        my_perror("Error: malloc failed in add_local\n");
        return 84;
    }
    new->name = my_strdup(name);
    new->value = value;
    new->next = *my_local;
    *my_local = new;
    return 0;
}

static int already_exists(char **args, local_t **my_local, int *i, char *value)
{
    local_t *temp_local = *my_local;

    while (temp_local != NULL) {
        if (my_strcmp(args[*i], temp_local->name) == 0) {
            free(temp_local->value);
            temp_local->value = value;
            return 0;
        }
        temp_local = temp_local->next;
    }
    return 1;
}

static char *get_value(char **args, int *i)
{
    int idx = *i;

    if (args[idx + 1] == NULL || my_strcmp(args[idx + 1], "=") != 0)
        return my_strdup("");
    if (my_strcmp(args[idx + 1], "=") == 0 && args[idx + 2] == NULL)
        return my_strdup("");
    return my_strdup(args[idx + 2]);
}

static int new_set(char **args, local_t **my_local, int *i)
{
    char *value = get_value(args, i);
    int error = 0;

    if (already_exists(args, my_local, i, value) == 0) {
        if (my_strcmp(value, "") != 0)
            *i = *i + 2;
        return error;
    }
    error = add_local(args[*i], my_local, value);
    if (my_strcmp(value, "") != 0)
        *i = *i + 2;
    return error;
}

static int print_local(local_t **my_local)
{
    local_t *temp_local = *my_local;

    while (temp_local != NULL) {
        my_printf("%s %s\n", temp_local->name, temp_local->value);
        temp_local = temp_local->next;
    }
    return 0;
}

int builtin_set(char **args, local_t **my_local)
{
    int error = 0;

    if (args[1] == NULL)
        return (print_local(my_local));
    for (int i = 1; args[i] != NULL; i++)
        error = new_set(args, my_local, &i);
        if (error == 84)
            return 84;
    return (0);
}

static void del_local(char *arg, local_t **local)
{
    local_t *pred_local = *local;
    local_t *actu_local = pred_local->next;

    if (my_strcmp(pred_local->name, arg) == 0) {
        *local = (*local)->next;
        pred_local->next = NULL;
        free_local(&pred_local);
        return;
    }
    while (actu_local != NULL) {
        if (my_strcmp(actu_local->name, arg) == 0) {
            pred_local->next = actu_local->next;
            actu_local->next = NULL;
            free_local(&actu_local);
            return;
        }
        pred_local = actu_local;
        actu_local = actu_local->next;
    }
}

int builtin_unset(char **args, local_t **my_local)
{
    if (*my_local == NULL)
        return 0;
    for (int i = 1; args[i] != NULL; i++)
        del_local(args[i], my_local);
    return 0;
}

int is_local(char **args, data_t *data)
{
    if (args == NULL)
        return 0;
    if (my_strcmp(args[0], "set") == 0) {
        if (builtin_set(args, &data->my_local) == 84)
            return (84);
        return (1);
    }
    if (my_strcmp(args[0], "unset") == 0) {
        builtin_unset(args, &data->my_local);
        return (1);
    }
    return (0);
}
