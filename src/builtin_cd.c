/*
** EPITECH PROJECT, 2024
** B-PSU-200-NCE-2-1-42sh-matteo.ludovici
** File description:
** builtin_cd.c
*/

#include "../include/mysh.h"

char *get_home_directory(char **envi)
{
    for (int i = 0; envi[i] != NULL; i++) {
        if (my_strncmp(envi[i], "HOME=", 5) == 0) {
            return envi[i] + 5;
        }
    }
    return NULL;
}

static int handle_cd_change(char *path, char *old_pwd)
{
    char temp_pwd[1024];
    int x;

    getcwd(old_pwd, 1024);
    x = chdir(path);
    if (x != 0) {
        my_printf("cd: %s: Not a directory.\n", path);
        return 1;
    }
    return 0;
}

int builtin_cd(char **args, char ***env)
{
    static char old_pwd[1024];
    char temp_pwd[1024];
    char *home = get_home_directory(*env);

    if (args[1] && my_strcmp(args[1], "-") == 0) {
        getcwd(temp_pwd, 1024);
        chdir(old_pwd);
        my_printf("%s\n", old_pwd);
        my_strcpy(old_pwd, temp_pwd);
        return 0;
    }
    if (!args[1] || args[1][0] == '~') {
        if (home == NULL) {
            my_putstr("cd: HOME not set.\n");
            return 1;
        }
        return handle_cd_change(home, old_pwd);
    }
    return handle_cd_change(args[1], old_pwd);
}
