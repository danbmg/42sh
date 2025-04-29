/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** list_to_tab.c
*/

#include "../include/mysh.h"

char **list_to_tab(node_t *head)
{
    int i;
    int len_list = get_lenght_list(head);
    node_t *temp = head;
    char **args = malloc(sizeof(char *) * (len_list + 1));

    if (args == NULL)
        return (NULL);
    for (i = 0; i < len_list; i++) {
        args[i] = temp->word;
        temp = temp->next;
    }
    args[len_list] = NULL;
    free_list(head);
    return (args);
}
