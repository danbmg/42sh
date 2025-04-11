/*
** EPITECH PROJECT, 2024
** count_digit_unsigned
** File description:
** created to do the same as count digit but for the unsigned int
*/

int count_digit_unsigned(unsigned int n)
{
    int r = 1;

    while (n > 9) {
        n = n / 10;
        r++;
    }
    return (r);
}
