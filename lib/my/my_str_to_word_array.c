/*
** EPITECH PROJECT, 2024
** delivery
** File description:
** my_str_to_word_array.c
*/

#include "my.h"
#include <stdlib.h>

int is_char_alphanumeric(char c)
{
    return ((c >= 48 && c <= 57) || (c >= 65 && c <= 90) ||
    (c >= 97 && c <= 122));
}

static void test_if_on_word(int *in_word, int *nb)
{
    if (!*in_word) {
        *nb = *nb + 1;
        *in_word = 1;
    }
}

int get_nb_word(char const *str)
{
    int i = 0;
    int nb = 0;
    int in_word = 0;

    for (i = 0; str[i] != '\0'; i++) {
        if (is_char_alphanumeric(str[i])) {
            test_if_on_word(&in_word, &nb);
        } else {
            in_word = 0;
        }
    }
    return nb;
}

void set_array_to_null(char **array_str, int nb_word)
{
    int i;

    for (i = 0; i < nb_word; i++) {
        array_str[i] = NULL;
    }
}

void extract_new_word(char const *str, char **array_str, int start, int end)
{
    int len = end - start;
    char *new_word = malloc(sizeof(char) * (len + 1));

    if (!new_word)
        return;
    for (int k = 0; k < len; k++) {
        new_word[k] = str[start + k];
    }
    new_word[len] = '\0';
    while (*array_str != NULL) {
        array_str++;
    }
    *array_str = new_word;
}

static int is_there_a_word(char const *str, char **array, int i, int j)
{
    if (i > j) {
        extract_new_word(str, array, j, i);
    }
    j = i + 1;
    return (j);
}

char **my_str_to_word_array(char const *str)
{
    int i = 0;
    int j = 0;
    int nb_word = get_nb_word(str);
    char **array_str = malloc(sizeof(char *) * (nb_word + 1));

    if (!array_str)
        return (NULL);
    set_array_to_null(array_str, nb_word);
    for (i = 0; str[i] != '\0'; i++) {
        if (!is_char_alphanumeric(str[i])) {
            j = is_there_a_word(str, array_str, i, j);
        }
    }
    if (j < i) {
        extract_new_word(str, array_str, j, i);
    }
    array_str[nb_word] = NULL;
    return (array_str);
}
