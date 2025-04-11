/*
** EPITECH PROJECT, 2024
** count_digit
** File description:
** count the number of digit of an int (- is counted if theres one)
*/

int count_digit(int n)
{
    int r = 1;
    int min = -2147483648;
    int max = 2147483648;

    if (n < 0) {
        n = -n;
        r++;
    }
    while (n > 9) {
        n = n / 10;
        r++;
    }
    return (r);
}
