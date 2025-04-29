/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** logic_commands.c
*/

#include "../include/mysh.h"

void free_tokens(char **tokens)
{
    if (!tokens)
        return;
    for (int i = 0; tokens[i]; i++)
        free(tokens[i]);
    free(tokens);
}

int execute_one_logic_command(data_t *data, logic_cmd_t *cmd)
{
    char **args = tokenize_str(cmd->command);
    char **alias_check = NULL;
    int status = 0;

    if (!args || !args[0]) {
        free_tokens(args);
        return 0;
    }
    alias_check = has_alias(args, data);
    if (alias_check != args) {
        free_tokens(args);
        args = alias_check;
    }
    status = execute_core(data, args);
    free_tokens(args);
    return status;
}

void execute_logic_commands(data_t *data,
    logic_cmd_t *logic_cmds, int cmd_count)
{
    int status = 0;

    for (int i = 0; i < cmd_count; i++) {
        status = execute_one_logic_command(data, &logic_cmds[i]);
        if ((logic_cmds[i].op == OP_AND && status != 0) ||
            (logic_cmds[i].op == OP_OR && status == 0))
            break;
    }
}
