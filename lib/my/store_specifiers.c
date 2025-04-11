/*
** EPITECH PROJECT, 2024
** store_specifiers
** File description:
** store all the specifiers fucntions
*/

#include <stdarg.h>
#include <stdlib.h>
#include "my.h"

void spe_s(va_list args, int *nb)
{
    char *str;

    str = va_arg(args, char *);
    my_putstr(str);
    *nb = *nb + my_strlen(str);
}

void spe_i(va_list args, int *nb)
{
    int i;

    i = va_arg(args, int);
    my_put_nbr(i);
    *nb = *nb + count_digit(i);
}

void spe_c(va_list args, int *nb)
{
    my_putchar(va_arg(args, int));
    *nb = *nb + 1;
}

void spe_percent(va_list args, int *nb)
{
    my_putchar('%');
    *nb = *nb + 1;
}

void spe_o(va_list args, int *nb)
{
    unsigned int max_u = 4294967295;
    unsigned int o;
    char *str = malloc(sizeof(char) * 30);

    o = va_arg(args, unsigned int);
    if (o < 0) {
        o = o + max_u;
    }
    str = my_change_uint_nbr_base(o, 8, 0, str);
    my_putstr(str);
    *nb = *nb + my_strlen(str);
    free(str);
}
