/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** my_strskip.c
*/

#include "my.h"
#include <stdlib.h>

char *my_strskip(char const *str, int n)
{
    int i = 0;
    char *new_str;

    if (n > my_strlen(str)) {
        return ("");
    }
    new_str = malloc(sizeof(char) * (my_strlen(str) - n + 1));
    while (str[i + n] != '\0') {
        new_str[i] = str[i + n];
        i++;
    }
    new_str[i + n] = '\0';
    return (new_str);
}
