/*
** EPITECH PROJECT, 2024
** my_strcat
** File description:
** description
*/

#include "my.h"

char *my_strcat(char *dest, char const *src)
{
    int len_dest = my_strlen(dest);
    int len_src = my_strlen(src);
    int i = 0;
    int j = 0;

    while (dest[i] != '\0') {
        i++;
    }
    while (j < len_src) {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
    return (dest);
}
