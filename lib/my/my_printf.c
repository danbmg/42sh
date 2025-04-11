/*
** EPITECH PROJECT, 2024
** my_printf
** File description:
** description
*/

#include <stdarg.h>
#include <stdio.h>
#include "my.h"

int process_percent(va_list args, char *strf, int *i, int *nb)
{
    int j = 0;
    void (*ptrf[14])(va_list args, int *nb) = {
        &spe_s, &spe_i, &spe_i,
        &spe_c, &spe_percent, &spe_o,
        &spe_u, &spe_x, &spe_x_upper,
        &spe_n, &spe_p, &spe_f,
        &spe_e, &spe_e_upper
    };
    int specifiers[14] = {'s', 'i', 'd', 'c', '%', 'o', 'u', 'x', 'X', 'n',
        'p', 'f', 'e', 'E'};

    for (j = 0; j < 14; j++) {
        if (strf[*i + 1] == specifiers[j]) {
            ptrf[j](args, nb);
        }
    }
    return (0);
}

int my_printf(char *strf, ...)
{
    va_list args;
    int i = 0;
    int nb = 0;

    va_start(args, strf);
    while (strf[i] != '\0') {
        if (strf[i] == '%') {
            process_percent(args, strf, &i, &nb);
            i = i + 2;
        } else {
            my_putchar(strf[i]);
            nb++;
            i++;
        }
    }
    va_end(args);
    return (nb);
}
