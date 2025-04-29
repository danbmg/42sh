/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** shell.c
*/

#include "../include/mysh.h"

static int get_nb_semicolon(char *str)
{
    int i = 0;
    int count = 0;

    while (str[i] != '\0') {
        if (str[i] == ';')
            count++;
        i++;
    }
    return (count);
}

static void remove_line_jump_and_tab(char *str)
{
    int len = my_strlen(str);
    int i;

    if (str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == '\t')
            str[i] = ' ';
    }
}

static char *get_shell_line(void)
{
    char *buffer = NULL;
    size_t line_size = 0;

    if (isatty(0) == 1)
        my_putstr("$> ");
    if (getline(&buffer, &line_size, stdin) != -1) {
        remove_line_jump_and_tab(buffer);
        return (buffer);
    }
    free(buffer);
    return (NULL);
}

static char *update_line(char **line)
{
    if (*line != NULL)
        free(*line);
    *line = get_shell_line();
    return (*line);
}

static void secure_spliting_semicolon(char **token, char **commands, int *i)
{
    while (**token == ' ' || **token == '\t')
        (*token)++;
    if (**token != '\0') {
        commands[*i] = my_strdup(*token);
        (*i)++;
    }
    *token = strtok(NULL, ";\n");
}

static char **split_semicolon(char *line, data_t *data)
{
    int i = 0;
    char **commands;
    char *line_copy = my_strdup(line);
    char *token;

    if (!line_copy)
        return NULL;
    data->nb_command = get_nb_semicolon(line) + 1;
    commands = malloc(sizeof(char *) * (data->nb_command + 1));
    token = strtok(line_copy, ";\n");
    while (token != NULL) {
        secure_spliting_semicolon(&token, commands, &i);
        token = strtok(NULL, ";\n");
    }
    commands[i] = NULL;
    data->nb_command = i;
    free(line_copy);
    return commands;
}

static int shell_pipe_loop(char **commands, data_t *data)
{
    char **args;
    int x = 0;

    for (int i = 0; i < data->nb_command; i++) {
        args = tokenize_str(commands[i]);
        if (args == NULL || args[0] == NULL) {
            free(args);
            continue;
        }
        x = execute_core(data, args);
    }
    return (x);
}

static char *read_and_prepare_line(data_t *data)
{
    char *line = NULL;

    if (update_line(&line) == NULL)
        return NULL;
    if (line)
        add_to_history(&data->history, line);
    if (handle_exclamation(&line, data))
        return line;
    return line;
}

static int process_line(data_t *data, char *line)
{
    char **commands = split_semicolon(line, data);
    int cmd_count = 0;
    logic_cmd_t *logic_cmds;

    if (!commands)
        return 84;
    reset_line(&data->line);
    data->line = my_strdup(line);
    logic_cmds = parse_logical_commands(line, &cmd_count);
    if (!logic_cmds) {
        free_array(commands);
        return 84;
    }
    execute_logic_commands(data, logic_cmds, cmd_count);
    free(logic_cmds);
    free_array(commands);
    return 0;
}

int shell_loop(data_t *data)
{
    char *line = NULL;
    int x = 0;

    while (1) {
        line = read_and_prepare_line(data);
        if (line == NULL)
            break;
        if (process_line(data, line) == 84)
            return 84;
        if (data->exit == 1)
            break;
        line = reset_line(&line);
    }
    return x;
}
