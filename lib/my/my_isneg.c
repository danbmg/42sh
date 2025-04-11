/*
** EPITECH PROJECT, 2024
** my_isneg.c
** File description:
** nothing to say
*/

#include "my.h"

int my_isneg(int n)
{
    char negatif = 'N';
    char positifAndNull = 'P';

    if (n < 0) {
        my_putchar(negatif);
    } else {
        my_putchar(positifAndNull);
    }
    my_putchar('\n');
}
