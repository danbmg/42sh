/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** args.c
*/

#include "../include/mysh.h"

static int is_separator(char c)
{
    return (c == ' ' || c == '\t');
}

static int is_quote(char c)
{
    return (c == '\'' || c == '"');
}

static char *malloc_token(int size)
{
    char *token = malloc(sizeof(char) * (size + 1));

    if (!token)
        return NULL;
    return token;
}

static char *copy_token(const char *src, int start, int end)
{
    char *token = malloc_token(end - start);

    if (!token)
        return NULL;
    strncpy(token, src + start, end - start);
    token[end - start] = '\0';
    return token;
}

static void add_token(token_info_t *info, int start, int end)
{
    if (end > start) {
        info->tokens[*(info->j)] = copy_token(info->src, start, end);
        if (info->tokens[*(info->j)] != NULL)
            (*(info->j))++;
    }
}

int handle_separator(tokenizer_t *t, token_info_t *info)
{
    char c = t->cmd_line[t->i];

    if (!t->in_quote && is_separator(c)) {
        add_token(info, t->start, t->i);
        t->i += strspn(t->cmd_line + t->i, " \t");
        t->start = t->i;
        return 1;
    }
    return 0;
}

int handle_end_quote(tokenizer_t *t, token_info_t *info)
{
    char c = t->cmd_line[t->i];

    if (t->in_quote && c == t->quote_char) {
        add_token(info, t->start, t->i);
        t->in_quote = 0;
        t->i++;
        t->start = t->i;
        return 1;
    }
    return 0;
}

int handle_start_quote(tokenizer_t *t)
{
    char c = t->cmd_line[t->i];

    if (is_quote(c) && !t->in_quote) {
        t->quote_char = c;
        t->in_quote = 1;
        t->i++;
        t->start = t->i;
        return 1;
    }
    return 0;
}

void tokenize_loop(const char *cmd_line, char **tokens, int *j)
{
    tokenizer_t t = {0};
    token_info_t info = {
        .tokens = tokens,
        .j = j,
        .src = cmd_line
    };

    t.cmd_line = cmd_line;
    while (cmd_line[t.i]) {
        if (handle_start_quote(&t))
            continue;
        if (handle_end_quote(&t, &info))
            continue;
        if (handle_separator(&t, &info))
            continue;
        t.i++;
    }
    add_token(&info, t.start, t.i);
}

char **tokenize_str(char *cmd_line)
{
    char **tokens = malloc(sizeof(char *) * 256);
    int j = 0;

    if (!tokens)
        return NULL;
    tokenize_loop(cmd_line, tokens, &j);
    tokens[j] = NULL;
    return tokens;
}
