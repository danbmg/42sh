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

void add_to_history(history_t **history, char *line)
{
    history_t *new = malloc(sizeof(history_t));

    if (!line || !line[0])
        return;
    if (!new)
        return;
    new->command = my_strdup(line);
    new->next = *history;
    *history = new;
}

void print_history(history_t *history)
{
    int i = 1;
    history_t *curr = history;

    while (curr != NULL) {
        my_printf("%d %s\n", i, curr->command);
        curr = curr->next;
        i++;
    }
}

int handle_exclamation(char *line, data_t *data)
{
    if (line && my_strcmp(line, "!") == 0) {
        print_history(data->history);
        line = reset_line(&line);
        return 1;
    }
    return 0;
}
