/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** free.c
*/

#include "../include/mysh.h"

void free_array(char **arr)
{
    if (!arr)
        return;
    for (int i = 0; arr[i]; i++)
        free(arr[i]);
    free(arr);
}

void free_struct(data_t *data)
{
    if (!data)
        return;
    if (data->my_env) {
        for (int i = 0; data->my_env[i]; i++)
            free(data->my_env[i]);
        free(data->my_env);
    }
    if (data->line)
        free(data->line);
    free(data);
}
