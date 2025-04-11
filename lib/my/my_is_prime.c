/*
** EPITECH PROJECT, 2024
** my_is_prime
** File description:
** c'est prime
*/

#include "my.h"

int my_is_prime(int nb)
{
    int i = 0;

    if (nb < 2) {
        return (0);
    }
    for (i = 2; i < nb; i++) {
        if (nb % i == 0) {
            return (0);
        }
    }
    return (1);
}
