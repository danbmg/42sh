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

char *my_change_uint_nbr_base(unsigned int n, int new_b, int ct, char *str)
{
    unsigned int a = n;
    unsigned int b = 0;

    if (a < 0) {
        a = a * -1;
    }
    b = a % new_b;
    if (ct == 1) {
        b = change_base_upper_u(new_b, a, b, str);
    } else {
        b = change_base_lower_u(new_b, a, b, str);
    }
    str[b] = '\0';
    my_revstr(str);
    return (str);
}

int change_base_upper_u(int new_b, unsigned int a, unsigned int b, char *str)
{
    int i = 0;

    while (a != 0) {
        if (b < 10) {
            str[i] = b + 48;
        }
        if (b > 9) {
            str[i] = b + 55;
        }
        a = a / new_b;
        b = a % new_b;
        i++;
    }
    return (i);
}

int change_base_lower_u(int new_b, unsigned int a, unsigned int b, char *str)
{
    int i = 0;

    while (a != 0) {
        if (b < 10) {
            str[i] = b + 48;
        }
        if (b > 9) {
            str[i] = b + 87;
        }
        a = a / new_b;
        b = a % new_b;
        i++;
    }
    return (i);
}
