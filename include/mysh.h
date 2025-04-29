/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** mysh.h
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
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

typedef struct history_s {
    char *command;
    int id;
    char *time_str;
    struct history_s *next;
} history_t;

typedef enum {
    OP_NONE,
    OP_AND,
    OP_OR
} logic_op_t;

typedef struct {
    char *command;
    logic_op_t op;
} logic_cmd_t;

typedef struct alias_s {
    char *name;
    char *command;
    struct alias_s *next;
} alias_t;

typedef struct data_a {
    char **my_env;
    char *line;
    int nb_command;
    int exit;
    int status;
    int status_pipe1;
    int status_pipe2;
    history_t *history;
    alias_t *alias_list;
} data_t;

typedef struct tokenizer_s {
    int i;
    int start;
    int in_quote;
    char quote_char;
    const char *cmd_line;
} tokenizer_t;

typedef struct token_info_s {
    char **tokens;
    int *j;
    const char *src;
} token_info_t;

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
char **has_alias(char **args, data_t *data);

// Builtin functions

char **alloc_str_array_plus_n(char **env, int n);
int builtin_unsetenv(char *cmd_line, char ***env);
char *find_redirection(char **args, const char *symbol);
char **remove_redirection(char **args);
int handle_input_redirection(char *filename);
int handle_output_redirection(char *filename, int append);
char *construct_path(char *command, char **env);
void execute_logic_commands(data_t *data,
    logic_cmd_t *logic_cmds, int cmd_count);
int handle_exclamation(char **line, data_t *data);
void print_history(history_t *history);
void add_to_history(history_t **history, char *line);
logic_cmd_t *parse_logical_commands(char *line, int *cmd_count);
char *reset_line(char **line);
char **list_to_tab(node_t *head);
int get_array_length(char **array);
int handle_too_few_arguments(char **args, int i);
void remove_alias(alias_t **alias_list, alias_t *curr, alias_t *prev);
int add_alias(alias_t **alias_list, int i, char **args);
void free_array(char **arr);
void free_struct(data_t *data);
#endif
