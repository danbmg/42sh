/*
** EPITECH PROJECT, 2024
** my_strncpy
** File description:
** description
*/

#include "my.h"

char *my_strncpy(char *dest, char const *src, int n)
{
    int i = 0;
    int len = 0;

    while (src[len] != '\0') {
        len++;
    }
    while (i < n) {
        dest[i] = src[i];
        i++;
    }
    if (n > len) {
        dest[i] = '\0';
    }
    return (dest);
}
