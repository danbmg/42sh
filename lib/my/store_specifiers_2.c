/*
** EPITECH PROJECT, 2024
** store_specifiers_2
** File description:
** too much function in the previous one
*/

#include <stdarg.h>
#include "my.h"
#include <stdlib.h>

void spe_u(va_list args, int *nb)
{
    unsigned int u;

    u = va_arg(args, int);
    my_put_unsigned_nbr(u);
    *nb = *nb + count_digit_unsigned(u);
}

void spe_x(va_list args, int *nb)
{
    unsigned int max_u = 4294967295;
    unsigned int x;
    char *str = malloc(sizeof(char) * 30);

    x = va_arg(args, int);
    if (x < 0) {
        x = x + max_u;
    }
    str = my_change_uint_nbr_base(x, 16, 0, str);
    my_putstr(str);
    *nb = *nb + my_strlen(str);
    free(str);
}

void spe_x_upper(va_list args, int *nb)
{
    unsigned int max_u = 4294967295;
    unsigned int X;
    char *str = malloc(sizeof(char) * 30);

    X = va_arg(args, int);
    if (X < 0) {
        X = X + max_u;
    }
    str = my_change_uint_nbr_base(X, 16, 1, str);
    my_putstr(str);
    *nb = *nb + my_strlen(str);
    free(str);
}

void spe_n(va_list args, int *nb)
{
    int *n;

    n = va_arg(args, int *);
    *n = *nb;
}

void spe_p(va_list args, int *nb)
{
    unsigned long long max_ull = 18446744073709551615ULL;
    unsigned long long p;
    char *str = malloc(sizeof(char) * 30);

    p = (unsigned long long)(va_arg(args, int *));
    if (p < 0) {
        p = p + max_ull;
    }
    str = my_change_ull_nbr_base(p, 16, str);
    my_putstr("0x");
    my_putstr(str);
    *nb = *nb + my_strlen(str) + 2;
    free(str);
}
