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

char *my_change_nbr_base(int n, int new_base, int ct, char *str)
{
    int a = n;
    int b = 0;

    if (a < 0) {
        a = a * -1;
    }
    b = a % new_base;
    if (ct == 1) {
        b = change_base_upper(new_base, a, b, str);
    } else {
        b = change_base_lower(new_base, a, b, str);
    }
    if (n < 0) {
        str[my_strlen(str)] = '-';
    }
    str[b] = '\0';
    my_revstr(str);
    return (str);
}

int change_base_upper(int new_base, int a, int b, char *str)
{
    int i = 0;

    while (a != 0) {
        if (b < 10) {
            str[i] = b + 48;
        }
        if (b > 9) {
            str[i] = b + 55;
        }
        a = a / new_base;
        b = a % new_base;
        i++;
    }
    return (i);
}

int change_base_lower(int new_base, int a, int b, char *str)
{
    int i = 0;

    while (a != 0) {
        if (b < 10) {
            str[i] = b + 48;
        }
        if (b > 9) {
            str[i] = b + 87;
        }
        a = a / new_base;
        b = a % new_base;
        i++;
    }
    return (i);
}
