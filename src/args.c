/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-minishell2-raphael.agramunt
** File description:
** args.c
*/

#include "../include/mysh.h"


char *check_if_local(char *token, local_t *local)
{
    local_t *temp_local = local;
    char *name;

    if (token == NULL)
        return NULL;
    if (token[0] != '$')
        return token;
    name = token + 1;
    while (temp_local != NULL) {
        if (my_strcmp(temp_local->name, name) == 0)
            return my_strdup(temp_local->value);
        temp_local = temp_local->next;
    }
    return token;
}

void remove_parentheses(char *str)
{
    int i = 0;
    int j = 0;

    while (str[i]) {
        if (str[i] != '(' && str[i] != ')') {
            str[j] = str[i];
            j++;
        }
        i++;
    }
    str[j] = '\0';
}

static char **list_to_tab(node_t *head)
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

char **tokenize_str(char *cmd_line, data_t *data)
{
    node_t *head = NULL;
    char *token = strtok(cmd_line, " \t");

    token = check_if_local(token, data->my_local);
    if (token != NULL)
        add_to_list(&head, token);
    while (token != NULL) {
        token = strtok(NULL, " \t");
        token = check_if_local(token, data->my_local);
        add_to_list(&head, token);
    }
    head = reverse_list(head);
    return (list_to_tab(head));
}
