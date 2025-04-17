/*
** EPITECH PROJECT, 2024
** B-CPE-200-NCE-2-1-robotfactory-matteo.ludovici
** File description:
** my_strrchr.c
*/

#include <stddef.h>

char *my_strchr(const char *str, int c)
{
    while (*str != '\0') {
        if (*str == (char)c) {
            return (char *)str;
        }
        str++;
    }
    return NULL;
}

char *my_strrchr(const char *str, int c)
{
    char *last_occurrence = NULL;

    while (*str != '\0') {
        if (*str == (char)c) {
            last_occurrence = (char *)str;
        }
        str++;
    }
    return last_occurrence;
}
