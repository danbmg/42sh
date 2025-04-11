/*
** EPITECH PROJECT, 2024
** my_revstr
** File description:
** description
*/

#include "my.h"

char *my_revstr(char *str)
{
    int i = 0;
    int len = 0;
    char temp;

    while (str[len] != '\0') {
        len++;
    }
    while (i < len / 2) {
        temp = str[i];
        str[i] = str[len - i - 1];
        str[len - i - 1] = temp;
        i++;
    }
    return (str);
}
