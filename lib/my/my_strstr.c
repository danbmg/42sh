/*
** EPITECH PROJECT, 2024
** my_strstr
** File description:
** description
*/

#include "my.h"
#include <stdlib.h>

char *my_strstr(char *str, char const *to_find)
{
    int i = 0;
    int j;

    if (to_find[0] == '\0') {
        return ((char *)str);
    }
    while (str[i] != '\0') {
        j = 0;
        while (str[i + j] != '\0' && to_find[j] != '\0' &&
    str[i + j] == to_find[j]) {
            j++;
        }
        if (to_find[j] == '\0') {
            return ((char *)&str[i]);
        }
        i++;
    }
    return (NULL);
}
