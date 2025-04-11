/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** my_strdup.c
*/

#include "my.h"
#include <stdlib.h>

char *my_strdup(const char *s)
{
    int i;
    int new_len = my_strlen(s);
    char *new_string;

    if (s == NULL)
        return (NULL);
    new_string = malloc(new_len + 1);
    if (new_string == NULL)
        return (NULL);
    for (i = 0; i < new_len; i++) {
        new_string[i] = s[i];
    }
    new_string[new_len] = '\0';
    return (new_string);
}
