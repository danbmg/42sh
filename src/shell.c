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

static char *reset_line(char **line)
{
    if (*line != NULL) {
        free(*line);
        *line = NULL;
    }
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
    char *token;

    data->nb_command = get_nb_semicolon(line) + 1;
    commands = malloc(sizeof(char *) * (data->nb_command + 1));
    if (commands == NULL) {
        perror("malloc in split_semicolon failed");
        return (NULL);
    }
    token = strtok(line, ";\n");
    while (token != NULL) {
        secure_spliting_semicolon(&token, commands, &i);
    }
    commands[i] = NULL;
    data->nb_command = i;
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

int shell_loop(data_t *data)
{
    char *line = NULL;
    char **commands;
    int x = 0;

    while (1) {
        line = update_line(&line);
        if (line == NULL)
            return (x);
        commands = split_semicolon(line, data);
        if (commands == NULL) {
            return (84);
        }
        data->line = my_strdup(line);
        x = shell_pipe_loop(commands, data);
        if (data->exit == 1)
            break;
        line = reset_line(&line);
    }
    return (x);
}
