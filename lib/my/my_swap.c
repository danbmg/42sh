/*
** EPITECH PROJECT, 2024
** my_swap
** File description:
** sa marche
*/

#include "my.h"

void my_swap(int *a, int *b)
{
    int temp = *a;

    *a = *b;
    *b = temp;
}
