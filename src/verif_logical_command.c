/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** verif_logical_command.c
*/

#include "../include/mysh.h"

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

static void free_and_reset(logic_cmd_t *cmds, int *cmd_count)
{
    free(cmds);
    *cmd_count = 0;
}

static int is_logical_operator(char *ptr)
{
    return (ptr[0] == '&' && ptr[1] == '&')
        || (ptr[0] == '|' && ptr[1] == '|');
}

static int starts_with_or(char *ptr)
{
    return (ptr[0] == '|' && ptr[1] == '|');
}

static void skip_operator(char **ptr)
{
    if ((*ptr)[0] == '&' && (*ptr)[1] == '&') {
        (*ptr) += 2;
        skip_spaces(ptr);
    }
}

static int has_command_after_operator(char *ptr)
{
    skip_spaces(&ptr);
    return (*ptr != '\0' && *ptr != '\n');
}

static int check_invalid_logical_command(char *ptr,
    logic_cmd_t *cmds, int *cmd_count, int i)
{
    if (cmds[i].command == NULL || cmds[i].command[0] == '\0') {
        write(2, "Invalid null command.\n", 23);
        free_and_reset(cmds, cmd_count);
        return 1;
    }
    if ((cmds[i].op == OP_AND || cmds[i].op == OP_OR)
        && !has_command_after_operator(ptr)) {
        write(2, "Invalid null command.\n", 23);
        free_and_reset(cmds, cmd_count);
        return 1;
    }
    if (is_logical_operator(ptr)) {
        write(2, "Invalid null command.\n", 23);
        free_and_reset(cmds, cmd_count);
        return 1;
    }
    return 0;
}

static int initial_logical_check(char **ptr, logic_cmd_t *cmds, int *cmd_count)
{
    skip_spaces(ptr);
    if (starts_with_or(*ptr)) {
        write(2, "Invalid null command.\n", 23);
        free(cmds);
        *cmd_count = 0;
        return 1;
    }
    skip_operator(ptr);
    return 0;
}

static int parse_one_logical_command(char **ptr,
    logic_cmd_t *cmds, int *i, int *cmd_count)
{
    int status = 0;

    skip_spaces(ptr);
    cmds[*i].command = extract_command(ptr);
    skip_spaces(&cmds[*i].command);
    cmds[*i].op = detect_operator(ptr);
    skip_spaces(ptr);
    status = check_invalid_logical_command(*ptr, cmds, cmd_count, *i);
    if (status)
        return 1;
    if (is_logical_operator(*ptr)) {
        write(2, "Invalid null command.\n", 23);
        free_and_reset(cmds, cmd_count);
        return 1;
    }
    (*i)++;
    return 0;
}

logic_cmd_t *parse_logical_commands(char *line, int *cmd_count)
{
    logic_cmd_t *cmds = malloc(sizeof(logic_cmd_t) * 128);
    char *ptr = line;
    int i = 0;

    if (!cmds)
        return NULL;
    if (initial_logical_check(&ptr, cmds, cmd_count))
        return NULL;
    while (*ptr) {
        if (parse_one_logical_command(&ptr, cmds, &i, cmd_count))
            return NULL;
    }
    *cmd_count = i;
    return cmds;
}
