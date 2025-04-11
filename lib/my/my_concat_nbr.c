/*
** EPITECH PROJECT, 2024
** my_concat_nbr
** File description:
** concatenate an int to another
*/

#include <stdlib.h>
#include "my.h"

int my_concat_nbr(int a, int b)
{
    int nb;
    int size_a = count_digit(a) + 1;
    int size_b = count_digit(b) + 1;
    int size_ab = size_a + size_b - 1;
    char *str_a;
    char *str_b;
    char *str_ab;

    str_a = malloc(sizeof(int) * size_a);
    str_b = malloc(sizeof(int) * size_b);
    str_ab = malloc(sizeof(int) * size_ab);
    my_int_to_str(a, str_a);
    my_int_to_str(b, str_b);
    my_strcat(str_ab, str_a);
    my_strcat(str_ab, str_b);
    nb = my_str_to_int(str_ab);
    return (nb);
}
