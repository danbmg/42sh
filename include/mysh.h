/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** mysh.h
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <signal.h>
#include "my.h"

#ifndef MYSH_H_
    #define MYSH_H_

typedef struct node_a {
    char *word;
    struct node_a *next;
} node_t;

typedef struct data_a {
    char **my_env;
    char *line;
    int nb_command;
    int exit;
    int status;
    int status_pipe1;
    int status_pipe2;
} data_t;

int shell_loop(data_t *data);
char **tokenize_str(char *cmd_line);
int get_lenght_list(node_t *head);
void free_list(node_t *head);
int add_to_list(node_t **head, char *token);
node_t *reverse_list(node_t *head);
int execute_core(data_t *data, char **args);
int execute_with_pipe(char **args, char ***env, data_t *data);
int execute_command(char **args, char ***env, data_t *data);
int is_builtin(char **args, data_t *data);
int get_env_size(char **env);
void free_env(char **env);

// Builtin functions

char **alloc_str_array_plus_n(char **env, int n);
int builtin_unsetenv(char *cmd_line, char ***env);
char *find_redirection(char **args, const char *symbol);
char **remove_redirection(char **args);
int handle_input_redirection(char *filename);
int handle_output_redirection(char *filename, int append);
char *construct_path(char *command, char **env);

#endif
