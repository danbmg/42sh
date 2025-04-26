/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** execute_pipe.c
*/

#include "../include/mysh.h"

static int test_args(char **args)
{
    int i = 0;
    int return_val = 0;

    while (args[i] != NULL)
        i++;
    if (args[0] == NULL || my_strcmp(args[0], "|") == 0)
        return_val = 1;
    if (i > 0 && my_strcmp(args[i - 1], "|") == 0)
        return_val = 1;
    if (return_val == 1)
        my_printf("Invalid null command.\n");
    return (return_val);
}

static char **split_pipe_args(char **args)
{
    int i = 0;

    while (args[i] != NULL && my_strcmp(args[i], "|") != 0)
        i++;
    if (args[i] == NULL)
        return NULL;
    args[i] = NULL;
    return &args[i + 1];
}

static int create_pipe(int pipe_fd[2])
{
    if (pipe(pipe_fd) == -1) {
        perror("Pipe failed");
        return 84;
    }
    return 0;
}

static int execute_first_command(char **cmd1, int pipe_fd[2], char ***env,
    data_t *data)
{
    pid_t pid = fork();
    int exit_status = 1;

    if (pid == -1)
        return perror("Fork failed"), 84;
    if (pid == 0) {
        close(pipe_fd[0]);
        dup2(pipe_fd[1], STDOUT_FILENO);
        close(pipe_fd[1]);
        execute_command(cmd1, env, data);
        if (WIFEXITED(data->status)) {
            exit_status = WEXITSTATUS(data->status);
        }
        if (!WIFEXITED(data->status) && WIFSIGNALED(data->status)) {
            exit_status = 128 + WTERMSIG(data->status);
        }
        exit(exit_status);
    }
    return (pid);
}

static int execute_second_command(char **cmd2, int pipe_fd[2], char ***env,
    data_t *data)
{
    pid_t pid = fork();
    int exit_status = 1;

    if (pid == -1)
        return perror("Fork failed"), 84;
    if (pid == 0) {
        close(pipe_fd[1]);
        dup2(pipe_fd[0], STDIN_FILENO);
        close(pipe_fd[0]);
        execute_command(cmd2, env, data);
        if (WIFEXITED(data->status)) {
            exit_status = WEXITSTATUS(data->status);
        }
        if (!WIFEXITED(data->status) && WIFSIGNALED(data->status)) {
            exit_status = 128 + WTERMSIG(data->status);
        }
        exit(exit_status);
        }
    return (pid);
}

int execute_with_pipe(char **args, char ***env, data_t *data)
{
    int pipe_fd[2];
    char **cmd2;
    pid_t pid1;
    pid_t pid2;

    if (test_args(args) == 1 || create_pipe(pipe_fd) != 0)
        return (1);
    cmd2 = split_pipe_args(args);
    if (cmd2 == NULL)
        return execute_command(args, env, data);
    pid1 = execute_first_command(args, pipe_fd, env, data);
    pid2 = execute_second_command(cmd2, pipe_fd, env, data);
    close(pipe_fd[0]);
    close(pipe_fd[1]);
    waitpid(pid1, &data->status_pipe1, 0);
    waitpid(pid2, &data->status_pipe2, 0);
    if (my_strcmp(cmd2[0], "cd") == 0)
        return is_builtin(cmd2, data);
    return 0;
}
