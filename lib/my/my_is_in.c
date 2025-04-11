/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** return the index where tha value is or -1 if it's not in it
*/

#include "my.h"

int my_is_in(char x, char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        if (str[i] == x) {
            return (i);
        }
        i++;
    }
    return (-1);
}
