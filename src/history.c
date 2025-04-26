/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** history.c
*/

#include "../include/mysh.h"

char *reset_line(char **line)
{
    if (*line != NULL) {
        free(*line);
        *line = NULL;
    }
    return (*line);
}

void skip_spaces(char **ptr)
{
    while (**ptr == ' ')
        (*ptr)++;
}

char *extract_command(char **ptr)
{
    char *start = *ptr;

    while (**ptr && !(**ptr == '&' && (*ptr)[1] == '&') &&
        !(**ptr == '|' && (*ptr)[1] == '|')) {
        (*ptr)++;
    }
    return start;
}

static char *get_current_time_str(void)
{
    time_t raw_time;
    struct tm *timeinfo;
    char *buffer = malloc(6);

    if (!buffer)
        return NULL;
    time(&raw_time);
    timeinfo = localtime(&raw_time);
    strftime(buffer, 6, "%H:%M", timeinfo);
    return buffer;
}

void add_to_history(history_t **history, char *line)
{
    static int id_counter = 1;
    history_t *new = malloc(sizeof(history_t));

    if (!line || !line[0] || !new)
        return;
    new->command = my_strdup(line);
    new->id = id_counter;
    id_counter++;
    new->time_str = get_current_time_str();
    new->next = *history;
    *history = new;
}

int handle_exclamation(char **line, data_t *data)
{
    if (*line && my_strcmp(*line, "!") == 0) {
        print_history(data->history);
        **line = '\0';
        return 1;
    }
    return 0;
}
