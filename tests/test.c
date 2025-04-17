/*
** EPITECH PROJECT, 2024
** test.c
** File description:
** test
*/

#include <ncurses.h>
#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include "../include/my.h"

Test(my_printf, simple_stri, .init = redirect_all_std)
{
    int nb = -21;
    double nb2 = 2.345;

    my_printf("%f %e", nb2, nb2);
    cr_assert_stdout_eq_str("2.345000 2.345000e+00");
}

Test(my_printf, specifier_p, .init = redirect_all_std)
{
    int value = 42;
    int *ptr = &value;
    
    // The exact output will depend on the pointer value, so we just check format
    my_printf("Pointer: %p", ptr);
    // Use a regex match instead of exact equality
    cr_assert_stdout_matches("Pointer: 0x[0-9a-f]+");
}

Test(my_printf, specifier_n, .init = redirect_all_std)
{
    int count = 0;
    
    my_printf("Hello%n World", &count);
    cr_assert_eq(count, 5);
    cr_assert_stdout_eq_str("Hello World");
}

Test(my_printf, specifier_E, .init = redirect_all_std)
{
    my_printf("%E", 12345.678);
    cr_assert_stdout_eq_str("1.234568E+04");
}

Test(my_strdup, null_string, .init = redirect_all_std)
{
    char *str = my_strdup("");
    
    cr_assert_not_null(str);
    cr_assert_str_empty(str);
    free(str);
}

Test(my_strdup, regular_string, .init = redirect_all_std)
{
    char *src = "Hello, World!";
    char *str = my_strdup(src);
    
    cr_assert_not_null(str);
    cr_assert_str_eq(str, src);
    free(str);
}

Test(my_strdup, single_character, .init = redirect_all_std)
{
    char *src = "A";
    char *str = my_strdup(src);
    
    cr_assert_not_null(str);
    cr_assert_str_eq(str, src);
    free(str);
}

Test(my_strdup, large_string, .init = redirect_all_std)
{
    char src[1000];
    memset(src, 'A', 999);
    src[999] = '\0';
    char *str = my_strdup(src);
    
    cr_assert_not_null(str);
    cr_assert_str_eq(str, src);
    free(str);
}

Test(my_perror, basic_output, .init = redirect_all_std)
{
    my_perror("Test error message");
    // The output goes to stderr, which is redirected by redirect_all_std
    cr_assert_stderr_eq_str("Test error message");
}

Test(my_isdigit, digit_characters)
{
    for (char c = '0'; c <= '9'; c++) {
        cr_assert_eq(my_isdigit(c), 1, "Expected my_isdigit to return 1 for digit '%c'", c);
    }
}

Test(my_isdigit, non_digit_characters)
{
    cr_assert_eq(my_isdigit('a'), 0);
    cr_assert_eq(my_isdigit('Z'), 0);
    cr_assert_eq(my_isdigit(' '), 0);
    cr_assert_eq(my_isdigit('\t'), 0);
    cr_assert_eq(my_isdigit('-'), 0);
}

Test(my_isspace, space_characters)
{
    cr_assert_eq(my_isspace(' '), 1);
    cr_assert_eq(my_isspace('\t'), 1);
    cr_assert_eq(my_isspace('\n'), 1);
    cr_assert_eq(my_isspace('\v'), 1);
    cr_assert_eq(my_isspace('\f'), 1);
    cr_assert_eq(my_isspace('\r'), 1);
}

Test(my_isspace, non_space_characters)
{
    cr_assert_eq(my_isspace('a'), 0);
    cr_assert_eq(my_isspace('1'), 0);
    cr_assert_eq(my_isspace('\0'), 0);
}

Test(my_str_to_int, positive_numbers)
{
    cr_assert_eq(my_str_to_int("123"), 123);
    cr_assert_eq(my_str_to_int("0"), 0);
    cr_assert_eq(my_str_to_int("42"), 42);
}

Test(my_str_to_int, negative_numbers)
{
    cr_assert_eq(my_str_to_int("-123"), -123);
    cr_assert_eq(my_str_to_int("-42"), -42);
}

Test(my_str_to_int, mixed_content)
{
    cr_assert_eq(my_str_to_int("123abc"), 123);
    cr_assert_eq(my_str_to_int("-45xyz"), -45);
}

Test(my_int_to_str, positive_numbers)
{
    char buffer[20];
    
    my_int_to_str(123, buffer);
    cr_assert_str_eq(buffer, "123");
    
    my_int_to_str(0, buffer);
    cr_assert_str_eq(buffer, "0");
    
    my_int_to_str(42, buffer);
    cr_assert_str_eq(buffer, "42");
}

Test(my_int_to_str, negative_numbers)
{
    char buffer[20];
    
    my_int_to_str(-123, buffer);
    cr_assert_str_eq(buffer, "-123");
    
    my_int_to_str(-1, buffer);
    cr_assert_str_eq(buffer, "-1");
}

Test(my_put_float, positive_numbers, .init = redirect_all_std)
{
    my_put_float(3.14159);
    cr_assert_stdout_eq_str("3.141590");
    
    // Reset stdout for next test
    cr_redirect_stdout();
    
    my_put_float(0.0);
    cr_assert_stdout_eq_str("0.000000");
}

Test(my_put_float, negative_numbers, .init = redirect_all_std)
{
    my_put_float(-2.718);
    cr_assert_stdout_eq_str("-2.718000");
}

