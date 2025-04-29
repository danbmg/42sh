/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** magic_quotes.c
*/

#include "../include/mysh.h"

static int is_quote(char c)
{
    return (c == '\'' || c == '"');
}

char *remove_surrounding_quotes(char *str)
{
    size_t len = strlen(str);
    char *new_str;

    if (len >= 2 && is_quote(str[0]) && str[len - 1] == str[0]) {
        new_str = malloc(sizeof(char) * (len - 1));
        if (!new_str)
            return NULL;
        strncpy(new_str, str + 1, len - 2);
        new_str[len - 2] = '\0';
        return new_str;
    }
    return strdup(str);
}

char **apply_magic_quotes(char **args)
{
    int i = 0;
    char **new_args;

    if (!args)
        return NULL;
    for (; args[i]; i++);
    new_args = malloc(sizeof(char *) * (i + 1));
    if (!new_args)
        return NULL;
    for (i = 0; args[i]; i++) {
        new_args[i] = remove_surrounding_quotes(args[i]);
    }
    new_args[i] = NULL;
    return new_args;
}

static void update_quote_state(char c, char *open_quote)
{
    if (*open_quote == 0)
        *open_quote = c;
    else if (c == *open_quote)
        *open_quote = 0;
}

static int check_unmatched_in_str(char *str)
{
    int i = 0;
    char open_quote = 0;

    while (str[i]) {
        if (is_quote(str[i])) {
            update_quote_state(str[i], &open_quote);
        }
        i++;
    }
    if (open_quote) {
        my_printf("Unmatched %c%c.\n", open_quote, open_quote);
        return (84);
    }
    return (0);
}

int check_unmatched_quotes(char **args)
{
    int i = 0;
    int res = 0;

    if (!args)
        return 0;
    while (args[i]) {
        res = check_unmatched_in_str(args[i]);
        if (res == 84) {
            return 84;
        }
        i++;
    }
    return 0;
}
