/*
** EPITECH PROJECT, 2024
** my_strncat
** File description:
** description
*/

#include "my.h"

char *my_strncat(char *dest, char const *src, int nb)
{
    int len_dest = my_strlen(dest);
    int len_src = my_strlen(src);
    int i = 0;
    int j = 0;

    while (dest[i] != '\0') {
        i++;
    }
    while (j < nb) {
        dest[i] = src[j];
        i++;
        j++;
    }
    dest[i] = '\0';
    return (dest);
}
