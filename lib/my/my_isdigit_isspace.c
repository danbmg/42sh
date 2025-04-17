/*
** EPITECH PROJECT, 2024
** second
** File description:
** my_isdigit_isspace.c
*/

int my_isdigit(char c)
{
    return c >= '0' && c <= '9';
}

int my_isspace(char c)
{
    return c == ' ' ||
        c == '\t' ||
        c == '\n' ||
        c == '\v' ||
        c == '\f' ||
        c == '\r';
}
