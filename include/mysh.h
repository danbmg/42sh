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
    #define MAX_CMD_COUNT 10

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

typedef struct local_s {
    char *name;
    char *value;
    struct local_s *next;
} local_t;

typedef struct data_a {
    char **my_env;
    local_t *my_local;
    char *line;
    int nb_command;
    int exit;
    int status;
    int status_pipe1;
    int status_pipe2;
    history_t *history;
} data_t;

void remove_parentheses(char *str);
void skip_spaces(char **ptr);
char *extract_command(char **ptr);
int shell_loop(data_t *data);
char **tokenize_str(char *cmd_line, data_t *data);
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
int execute_logic_commands(data_t *data,
    logic_cmd_t *logic_cmds, int cmd_count);
int handle_exclamation(char **line, data_t *data);
void print_history(history_t *history);
void add_to_history(history_t **history, char *line);
logic_cmd_t *parse_logical_commands(char *line, int *cmd_count);
char *reset_line(char **line);
int builtin_cd(char **args, char ***env);
char **apply_magic_quotes(char **args);
int check_unmatched_quotes(char **args);

int is_local(char **args, data_t *data);
void free_local(local_t **my_local);

#endif
