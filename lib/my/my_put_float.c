/*
** EPITECH PROJECT, 2024
** my_put_float
** File description:
** description
*/

#include "my.h"
#include <stdlib.h>
#include <stdio.h>

int round_up(char *str)
{
    int i = 5;

    while (i >= 0) {
        if (str[i] < '9') {
            str[i] = str[i] + 1;
            return (0);
        } else {
            str[i] = '0';
        }
        i--;
    }
    return (1);
}

char *process_float_end(char *str, float f_end, int *pip)
{
    int i = 0;
    int temp = 0;

    while (i < 6) {
        f_end = f_end * 10;
        temp = (int)(f_end);
        str[i] = temp + '0';
        f_end = f_end - temp;
        i++;
    }
    str[i] = '\0';
    if ((int)(f_end * 10) >= 5) {
        *pip = round_up(str);
    } else {
        *pip = 0;
    }
    return (str);
}

void my_put_float(float f)
{
    int f_start;
    int pip = 0;
    float f_end;
    char *str;

    str = malloc(sizeof(char) * 7);
    if (f < 0) {
        f = f * -1;
        my_putchar('-');
    }
    f_start = (int)(f);
    f_end = f - f_start;
    str = process_float_end(str, f_end, &pip);
    f_start = f_start + pip;
    my_put_nbr(f_start);
    my_putchar('.');
    my_putstr(str);
    free(str);
}
