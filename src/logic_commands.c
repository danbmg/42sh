/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** logic_commands.c
*/

#include "../include/mysh.h"

void execute_logic_commands(data_t *data,
    logic_cmd_t *logic_cmds, int cmd_count)
{
    char **args;
    int status;

    for (int i = 0; i < cmd_count; i++) {
        args = tokenize_str(logic_cmds[i].command, data);
        if (!args || !args[0]) {
            free(args);
            continue;
        }
        status = execute_core(data, args);
        free(args);
        if (logic_cmds[i].op == OP_AND && status != 0)
            break;
        if (logic_cmds[i].op == OP_OR && status == 0)
            break;
    }
}
