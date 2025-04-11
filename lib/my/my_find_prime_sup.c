/*
** EPITECH PROJECT, 2024
** my_find_prime_sup
** File description:
** this is a description
*/

#include "my.h"

int my_find_prime_sup(int nb)
{
    while (1) {
        if (my_is_prime(nb) != 1) {
            nb++;
        } else {
            return (nb);
        }
    }
}
