/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** execute.c
*/

#include "../include/mysh.h"

static int has_pipe(char **args)
{
    int i = 0;

    while (args[i] != NULL) {
        if (my_strcmp(args[i], "|") == 0)
            return (1);
        i++;
    }
    return (0);
}

static void kill_child(char *path)
{
    free(path);
    exit(1);
}

static int child(char *path, char **args, char ***env)
{
    execve(path, args, *env);
    my_printf("%s: Command not found.\n", args[0]);
    kill_child(path);
    return (0);
}

static int handle_fork_error(void)
{
    my_perror("Error: failed to fork\n");
    return (84);
}

int setup_redirections(char **args)
{
    char *infile = find_redirection(args, "<");
    char *outfile = find_redirection(args, ">");
    char *append_out = find_redirection(args, ">>");

    if (!outfile)
        outfile = append_out;
    if (infile && handle_input_redirection(infile) == 84)
        exit(84);
    if (outfile && handle_output_redirection(outfile,
        append_out != NULL) == 84)
        exit(84);
    return (0);
}

int execute_child_process(char **args, char ***env)
{
    int result;
    char **clean_args;
    char *path;
    char **quoted_args;

    setup_redirections(args);
    clean_args = remove_redirection(args);
    quoted_args = apply_magic_quotes(clean_args);
    path = construct_path(quoted_args[0], *env);
    result = child(path, quoted_args, env);
    free(clean_args);
    free(path);
    return (result);
}

static int launch_and_wait(char **args, char ***env, data_t *data, int x)
{
    pid_t id;

    if (x == 1 || x == 42)
        return 0;
    if (x == 84 || check_unmatched_quotes(args) == 84)
        return 1;
    id = fork();
    if (id == -1)
        return handle_fork_error();
    if (id == 0)
        execute_child_process(args, env);
    waitpid(id, &data->status, 0);
    return -1;
}

int execute_command(char **args, char ***env, data_t *data)
{
    int x = is_builtin(args, data);
    int res = launch_and_wait(args, env, data, x);
    int signal;

    if (res != -1)
        return res;
    if (WIFSIGNALED(data->status)) {
        signal = WTERMSIG(data->status);
        if (signal == SIGSEGV)
            return 139;
        return 128 + signal;
    }
    if (WIFEXITED(data->status))
        return WEXITSTATUS(data->status);
    return 1;
}

int execute_core(data_t *data, char **args)
{
    int x = 0;
    int status;

    if (has_pipe(args) == 1) {
        x = execute_with_pipe(args, &data->my_env, data);
        if (data->status_pipe1 == 256 || data->status_pipe2 == 256)
            return (1);
        return (x);
    } else {
        status = execute_command(args, &data->my_env, data);
        return status;
    }
}
