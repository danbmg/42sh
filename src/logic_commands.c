/*
** EPITECH PROJECT, 2024
** 42sh
** File description:
** logic_commands.c
*/

#include "../include/mysh.h"

char *str_trim(char *str)
{
    char *end;

    while (*str == ' ' || *str == '\t')
        str++;
    end = str + strlen(str) - 1;
    while (end > str && (*end == ' ' || *end == '\t')) {
        *end = '\0';
        end--;
    }
    return str;
}

char **split_commands(const char *line)
{
    char **commands = malloc(sizeof(char *) * (MAX_CMD_COUNT + 1));
    int cmd_count = 0;
    char *line_copy = strdup(line);
    char *token = strtok(line_copy, "&&||");

    while (token != NULL && cmd_count < MAX_CMD_COUNT) {
        commands[cmd_count] = strdup(token);
        cmd_count++;
        token = strtok(NULL, "&&||");
    }
    commands[cmd_count] = NULL;
    free(line_copy);
    return commands;
}

void cleanup_commands(char **commands)
{
    for (int i = 0; commands[i] != NULL; i++) {
        free(commands[i]);
    }
    free(commands);
}

static int check_status(int status)
{
    if (status == 42)
        return 0;
    if (status == 84)
        return 1;
    return status;
}

int execute_logic_commands_core(data_t *data,
    logic_cmd_t *logic_cmds, int cmd_count)
{
    char **args;
    int status;

    for (int i = 0; i < cmd_count; i++) {
        logic_cmds[i].command = str_trim(logic_cmds[i].command);
        args = tokenize_str(logic_cmds[i].command, data);
        if (!args || !args[0])
            continue;
        status = is_builtin(args, data);
        if (status != 42 && status != 84)
            status = execute_core(data, args);
        status = check_status(status);
        free(args);
        if (logic_cmds[i].op == OP_AND && status != 0)
            break;
        if (logic_cmds[i].op == OP_OR && status == 0)
            break;
    }
    return status;
}

int execute_logic_commands(data_t *data,
    logic_cmd_t *logic_cmds, int cmd_count)
{
    char **commands = split_commands(data->line);
    int status = execute_logic_commands_core(data, logic_cmds, cmd_count);

    if (status != 0)
        return status;
    cleanup_commands(commands);
    return 0;
}
