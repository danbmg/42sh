/*
** EPITECH PROJECT, 2024
** my_int_to_str
** File description:
** turn an int to a string
*/

#include "my.h"

static void add_char_to_str(char *str, int *index, char c)
{
    str[*index] = c;
    (*index)++;
}

static void handle_zero_case(char *str, int *index)
{
    add_char_to_str(str, index, '0');
    str[*index] = '\0';
}

static void handle_negative(int *n, int *is_negative)
{
    if (*n < 0) {
        *is_negative = 1;
        *n = -(*n);
    }
}

void my_int_to_str(int n, char *str)
{
    int i = 0;
    int is_negative = 0;

    if (n == 0) {
        handle_zero_case(str, &i);
        return;
    }
    handle_negative(&n, &is_negative);
    while (n > 0) {
        add_char_to_str(str, &i, (n % 10) + '0');
        n /= 10;
    }
    if (is_negative)
        add_char_to_str(str, &i, '-');
    str[i] = '\0';
    my_revstr(str);
}
