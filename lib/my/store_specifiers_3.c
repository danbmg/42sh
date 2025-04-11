/*
** EPITECH PROJECT, 2024
** store_specifiers_3
** File description:
** lack of storage in store specifier2
*/

#include <stdarg.h>
#include "my.h"

float my_formate_float_to_scn(float f, int *count)
{
    int f_start = (int)(f);

    while (f_start >= 10) {
        f = f / 10;
        *count = *count + 1;
        f_start = (int)(f);
    }
    while (f_start < 1) {
        f = f * 10;
        *count = *count - 1;
        f_start = (int)(f);
    }
    return (f);
}

void spe_e_power(int count, int case_size)
{
    if (case_size == 1) {
        case_size = 69;
    } else {
        case_size = 101;
    }
    my_putchar(case_size);
    if (count < 0) {
        count = count * -1;
        my_putchar('-');
    } else {
        my_putchar('+');
    }
    if (count <= 9) {
        my_put_nbr(0);
        my_put_nbr(count);
    } else {
        my_put_nbr(count);
    }
}

void spe_f(va_list args, int *nb)
{
    float f;
    int count;

    f = (float)(va_arg(args, double));
    count = (int)(f);
    my_put_float(f);
    *nb = *nb + count_digit(count) + 7;
}

void spe_e(va_list args, int *nb)
{
    float f;
    int count = 0;
    int f_start;

    f = va_arg(args, double);
    if (f < 0) {
        f = f * -1;
        my_putchar('-');
        *nb = *nb + 1;
    }
    if (f < 10 && (f >= 1)) {
        my_put_float(f);
    } else {
        f = my_formate_float_to_scn(f, &count);
        my_put_float(f);
    }
    spe_e_power(count, 0);
    *nb = *nb + 12;
}

void spe_e_upper(va_list args, int *nb)
{
    float f;
    int count = 0;
    int f_start;

    f = va_arg(args, double);
    if (f < 0) {
        f = f * -1;
        my_putchar('-');
        *nb = *nb + 1;
    }
    if (f < 10 && (f >= 1)) {
        my_put_float(f);
    } else {
        f = my_formate_float_to_scn(f, &count);
        my_put_float(f);
    }
    spe_e_power(count, 1);
    *nb = *nb + 12;
}
