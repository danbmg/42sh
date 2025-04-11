/*
** EPITECH PROJECT, 2024
** my_str_to_int
** File description:
** convert a str to an int
*/

int my_str_to_int(char *str)
{
    int i = 0;
    int sign = 1;
    int nb = 0;

    if (str[i] == '-') {
        i = i + 1;
        sign = sign * -1;
    }
    while (str[i] != '\0') {
        if (str[i] >= 48 && str[i] <= 57) {
            nb = nb * 10 + (str[i] - 48);
        } else {
            break;
        }
        i++;
    }
    return (nb * sign);
}
