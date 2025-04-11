/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell1-raphael.agramunt
** File description:
** linked_list.c
*/

#include "../include/mysh.h"


void free_list(node_t *head)
{
    node_t *temp;

    while (head) {
        temp = head->next;
        free(head);
        head = temp;
    }
}

node_t *reverse_list(node_t *head)
{
    node_t *prev = NULL;
    node_t *current = head;
    node_t *next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    return prev;
}

int get_lenght_list(node_t *head)
{
    int i = 0;

    while (head != NULL) {
        head = head->next;
        i++;
    }
    return (i);
}

int add_to_list(node_t **head, char *token)
{
    node_t *new_node = malloc(sizeof(node_t));

    if (new_node == NULL) {
        my_perror("Error: failed to malloc node\n");
        return (84);
    }
    new_node->word = token;
    new_node->next = *head;
    *head = new_node;
    return (0);
}
