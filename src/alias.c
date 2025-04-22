    /*
    ** EPITECH PROJECT, 2024
    ** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
    ** File description:
    ** alias.c
    */

    #include "../include/mysh.h"


    int add_alias(alias_t **alias_list, int i, char **args)
    {
        alias_t *new = malloc(sizeof(alias_t));

        if (args[i + 1] == NULL || args[i + 2] == NULL) {
            return 84;
        }
        if (!new)
        return 84;
        new->name = strdup(args[i + 1]);
        new->command = strdup(args[i +2]);
        if (!new->name || !new->command) {
            free(new->name);
            free(new->command);
            free(new);
            return 84;
        }
        new->next = *alias_list;
        *alias_list = new;
        return 0;
    }

    int delete_alias(alias_t **alias_list, int i, char **args)
    {
        alias_t *curr = *alias_list;
        alias_t *prev = NULL;

        if (args[i + 1] == NULL) {
            printf("unalias: Too few arguments\n");
            return 84;
        }
        while (curr != NULL) {
            if (strcmp(curr->name, args[i + 1]) == 0) {
                if (prev == NULL)
                    *alias_list = curr->next;
                else
                    prev->next = curr->next;
                free(curr->name);
                free(curr->command);
                free(curr);
                return 0;
            }
            prev = curr;
            curr = curr->next;
        }
        return 84;
    }

    char *check_alias_list(alias_t **alias_list, char **args, int i)
    {
        alias_t *curr = *alias_list;

        while (curr != NULL) {
            if (strcmp(curr->name, args[i]) == 0) {
                printf("curr = %s\n", curr->command);
                return curr->command;
            }
        }
        return ("Not found");
    }

    char **has_alias(char **args, data_t *data)
    {
        char alias[1000];

        for (int i = 0; args[i] != NULL; i++) {
            if (strcmp("alias", args[i]) == 0) {
                add_alias(&data->alias_list, i, args);
            }
            if (strcmp("unalias", args[i]) == 0) {
                delete_alias(&data->alias_list, i, args);
            }
            alias = check_alias_list(&data->alias_list, args, i);
            if (strcmp(alias, "Not found")) {
                return (args);
            }
        }
        return (args);
    }