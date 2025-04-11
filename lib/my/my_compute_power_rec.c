/*
** EPITECH PROJECT, 2024
** my_compute_power_rec
** File description:
** POWERRRRR
*/

#include "my.h"

int my_compute_power_rec(int nb, int p)
{
    if (p < 0) {
        return (0);
    } else {
        if (p < 1) {
            return (1);
        } else {
            return (nb * my_compute_power_rec(nb, p - 1));
        }
    }
}
