/*
** EPITECH PROJECT, 2024
** name
** File description:
** description
*/

#include "my.h"

int my_str_isnum(char const *str)
{
    int i = 0;

    for (i = 0; i < my_strlen(str); i++) {
        if (str[i] < 48 || str[i] > 57) {
            return (1);
        }
    }
    return (0);
}
