/*
** EPITECH PROJECT, 2024
** my_put_unsigned_nbr
** File description:
** why 4 billion
*/

#include "my.h"

int my_put_unsigned_nbr(unsigned int nb)
{
    unsigned int max = 4294967295;

    if (nb < 0) {
        nb = nb + max;
    }
    if (nb >= 10) {
        my_put_nbr(nb / 10);
    }
    my_putchar((nb % 10) + 48);
}
