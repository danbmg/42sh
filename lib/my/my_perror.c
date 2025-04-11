/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** my_perror.c
*/

#include "my.h"
#include <unistd.h>

void my_putchar_error(char c)
{
    write(2, &c, 1);
}

void my_perror(const char *str)
{
    int i = 0;

    while (str[i] != '\0') {
        my_putchar_error(str[i]);
        i++;
    }
}
