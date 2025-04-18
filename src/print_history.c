/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** print_history.c
*/

#include "../include/mysh.h"

static int count_history_entries(history_t *history)
{
    int count = 0;

    for (; history; history = history->next)
        count++;
    return count;
}

static history_t **create_ordered_history_array(history_t *history, int count)
{
    history_t **ordered = malloc(sizeof(history_t *) * count);
    history_t *tmp;

    if (!ordered)
        return NULL;
    tmp = history;
    for (int i = count - 1; i >= 0; i--) {
        ordered[i] = tmp;
        tmp = tmp->next;
    }
    return ordered;
}

static void display_history(history_t **ordered, int count)
{
    for (int i = 0; i < count; i++) {
        printf("%5d  %s   %s\n",
            ordered[i]->id,
            ordered[i]->time_str,
            ordered[i]->command);
    }
}

void print_history(history_t *history)
{
    int count;
    history_t **ordered;

    if (!history)
        return;
    count = count_history_entries(history);
    ordered = create_ordered_history_array(history, count);
    if (!ordered)
        return;
    display_history(ordered, count);
    free(ordered);
}
