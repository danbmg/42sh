/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** history.c
*/

#include "../include/mysh.h"
#include <time.h>

char *reset_line(char **line)
{
    if (*line != NULL) {
        free(*line);
        *line = NULL;
    }
    return (*line);
}

static logic_op_t detect_operator(char **ptr)
{
    if ((*ptr)[0] == '&' && (*ptr)[1] == '&') {
        (*ptr)[0] = '\0';
        (*ptr)++;
        (*ptr)[0] = '\0';
        (*ptr)++;
        return OP_AND;
    }
    if ((*ptr)[0] == '|' && (*ptr)[1] == '|') {
        (*ptr)[0] = '\0';
        (*ptr)++;
        (*ptr)[0] = '\0';
        (*ptr)++;
        return OP_OR;
    }
    return OP_NONE;
}

static void skip_spaces(char **ptr)
{
    while (**ptr == ' ')
        (*ptr)++;
}

static char *extract_command(char **ptr)
{
    char *start = *ptr;

    while (**ptr && !(**ptr == '&' && (*ptr)[1] == '&') &&
        !(**ptr == '|' && (*ptr)[1] == '|')) {
        (*ptr)++;
    }
    return start;
}

logic_cmd_t *parse_logical_commands(char *line, int *cmd_count)
{
    logic_cmd_t *cmds = malloc(sizeof(logic_cmd_t) * 128);
    char *ptr = line;
    int i = 0;

    while (*ptr) {
        cmds[i].command = extract_command(&ptr);
        cmds[i].op = detect_operator(&ptr);
        skip_spaces(&ptr);
        i++;
    }
    *cmd_count = i;
    return cmds;
}

char *get_current_time_str(void)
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
    new->id = id_counter++;
    new->time_str = get_current_time_str();
    new->next = *history;
    *history = new;
}


void print_history(history_t *history)
{
    if (!history)
        return;

    history_t *curr = history;

    // L'historique est en ordre inverse → on le stocke dans un tableau pour trier dans le bon sens
    int count = 0;
    history_t *tmp = curr;
    while (tmp) {
        count++;
        tmp = tmp->next;
    }

    history_t **ordered = malloc(sizeof(history_t *) * count);
    tmp = history;
    for (int i = count - 1; i >= 0; i--) {
        ordered[i] = tmp;
        tmp = tmp->next;
    }

    for (int i = 0; i < count; i++) {
        printf("%5d  %s   %s\n", ordered[i]->id, ordered[i]->time_str, ordered[i]->command);
    }

    free(ordered);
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

