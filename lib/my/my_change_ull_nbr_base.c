/*
** EPITECH PROJECT, 2024
** my_change_base
** File description:
** change the base of an int, only from decimal,
** return a string because there can be letter in it,
** upper case if case_type == 1 lower case else
*/

#include "my.h"
#include <stdlib.h>

char *my_change_ull_nbr_base(unsigned long long n, int k, char *str)
{
    unsigned long long a = n;
    unsigned long long b = 0;
    int size_str = 0;

    if (a < 0) {
        a = a * -1;
    }
    b = a % k;
    size_str = calc_lw_ull(k, a, b, str);
    str[size_str] = '\0';
    my_revstr(str);
    return (str);
}

int calc_lw_ull(int k, unsigned long long a, unsigned long long b, char *str)
{
    int i = 0;

    while (a != 0) {
        if (b < 10) {
            str[i] = b + 48;
        }
        if (b > 9) {
            str[i] = b + 87;
        }
        a = a / k;
        b = a % k;
        i++;
    }
    return (i);
}
