/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** redirection.c
*/

#include "../../include/mysh.h"

int get_arg_count(char **args)
{
    int count = 0;

    while (args[count] != NULL)
        count++;
    return count;
}

char *find_redirection(char **args, const char *symbol)
{
    for (int i = 0; args[i] != NULL; i++) {
        if (my_strcmp(args[i], symbol) == 0 && args[i + 1] != NULL)
            return args[i + 1];
    }
    return (NULL);
}

char **remove_redirection(char **args)
{
    int i = 0;
    int j = 0;
    char **clean_args = malloc(sizeof(char *) * (get_arg_count(args) + 1));

    while (args[i] != NULL) {
        if (my_strcmp(args[i], "<") == 0 || my_strcmp(args[i], ">") == 0 ||
            my_strcmp(args[i], ">>") == 0) {
            i += 2;
        } else {
            clean_args[j] = args[i];
            i++;
            j++;
        }
    }
    clean_args[j] = NULL;
    return clean_args;
}

int handle_input_redirection(char *filename)
{
    int fd = open(filename, O_RDONLY);

    if (fd == -1) {
        perror("Error opening input file");
        return 84;
    }
    dup2(fd, STDIN_FILENO);
    close(fd);
    return 0;
}

int handle_output_redirection(char *filename, int append)
{
    int flags = O_WRONLY | O_CREAT | (append ? O_APPEND : O_TRUNC);
    int fd = open(filename, flags, 0644);

    if (fd == -1) {
        perror("Error opening output file");
        return 84;
    }
    dup2(fd, STDOUT_FILENO);
    close(fd);
    return 0;
}
