/*
** EPITECH PROJECT, 2024
** my_compute_square_root
** File description:
** c'est carré
*/

#include "my.h"

int my_compute_square_root(int nb)
{
    int i = 0;
    int v = 0;

    while (v < nb) {
        i++;
        v = i * i;
    }
    if (v != nb) {
        return (0);
    } else {
        return (i);
    }
}
