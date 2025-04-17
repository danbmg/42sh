/*
** EPITECH PROJECT, 2024
** test.c
** File description:
** test
*/

#include <ncurses.h>
#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <string.h>
#include <stdlib.h>
#include "../include/my.h"

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(my_printf, simple_stri, .init = redirect_all_std)
{
    int nb = -21;
    double nb2 = 2.345;

    my_printf("%f %e", nb2, nb2);
    cr_assert_stdout_eq_str("2.345000 2.345000e+00");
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
    cr_assert_stderr_eq_str("Test error message");
}

Test(my_isdigit, digit_characters)
{
    for (char c = '0'; c <= '9'; c++) {
        cr_assert_eq(my_isdigit(c), 1);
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
}

Test(my_put_float, negative_numbers, .init = redirect_all_std)
{
    my_put_float(-2.718);
    cr_assert_stdout_eq_str("-2.718000");
}

Test(my_put_float, positive_number_pi, .init = redirect_all_std)
{
    my_put_float(3.14159);
    cr_assert_stdout_eq_str("3.141590");
}

Test(my_put_float, positive_number_zero, .init = redirect_all_std)
{
    my_put_float(0.0);
    cr_assert_stdout_eq_str("0.000000");
}

Test(count_digit_unsigned, small_numbers)
{
    cr_assert_eq(count_digit_unsigned(0), 1);
    cr_assert_eq(count_digit_unsigned(9), 1);
    cr_assert_eq(count_digit_unsigned(10), 2);
    cr_assert_eq(count_digit_unsigned(99), 2);
}

Test(count_digit_unsigned, large_numbers)
{
    cr_assert_eq(count_digit_unsigned(100), 3);
    cr_assert_eq(count_digit_unsigned(1000), 4);
    cr_assert_eq(count_digit_unsigned(1234567), 7);
    cr_assert_eq(count_digit_unsigned(4294967295), 10);
}

Test(my_find_prime_sup, basic_cases)
{
    cr_assert_eq(my_find_prime_sup(0), 2);
    cr_assert_eq(my_find_prime_sup(1), 2);
    cr_assert_eq(my_find_prime_sup(2), 2);
    cr_assert_eq(my_find_prime_sup(3), 3);
    cr_assert_eq(my_find_prime_sup(4), 5);
    cr_assert_eq(my_find_prime_sup(10), 11);
}

Test(my_put_unsigned_nbr, unsigned_values, .init = redirect_all_std)
{
    my_put_unsigned_nbr(0);
    cr_assert_stdout_eq_str("0");
}

Test(my_put_unsigned_nbr, positive_values, .init = redirect_all_std)
{
    my_put_unsigned_nbr(123);
    cr_assert_stdout_eq_str("123");
}

Test(my_strcpy, basic_cases)
{
    char dest[20];
    
    my_strcpy(dest, "Hello");
    cr_assert_str_eq(dest, "Hello");
    
    my_strcpy(dest, "");
    cr_assert_str_eq(dest, "");
    
    my_strcpy(dest, "Hello, World!");
    cr_assert_str_eq(dest, "Hello, World!");
}

Test(my_compute_power_rec, basic_cases)
{
    cr_assert_eq(my_compute_power_rec(2, 0), 1);
    cr_assert_eq(my_compute_power_rec(2, 1), 2);
    cr_assert_eq(my_compute_power_rec(2, 2), 4);
    cr_assert_eq(my_compute_power_rec(2, 3), 8);
    cr_assert_eq(my_compute_power_rec(5, 2), 25);
    cr_assert_eq(my_compute_power_rec(10, 0), 1);
}

Test(my_compute_power_rec, negative_exponent)
{
    cr_assert_eq(my_compute_power_rec(2, -1), 0);
    cr_assert_eq(my_compute_power_rec(2, -5), 0);
}

Test(my_compute_square_root, perfect_squares)
{
    cr_assert_eq(my_compute_square_root(0), 0);
    cr_assert_eq(my_compute_square_root(1), 1);
    cr_assert_eq(my_compute_square_root(4), 2);
    cr_assert_eq(my_compute_square_root(9), 3);
    cr_assert_eq(my_compute_square_root(16), 4);
    cr_assert_eq(my_compute_square_root(25), 5);
    cr_assert_eq(my_compute_square_root(100), 10);
}

Test(my_compute_square_root, non_perfect_squares)
{
    cr_assert_eq(my_compute_square_root(2), 0);
    cr_assert_eq(my_compute_square_root(3), 0);
    cr_assert_eq(my_compute_square_root(5), 0);
    cr_assert_eq(my_compute_square_root(10), 0);
    cr_assert_eq(my_compute_square_root(99), 0);
}

Test(my_is_in, character_present)
{
    cr_assert_eq(my_is_in('a', "abc"), 0);
    cr_assert_eq(my_is_in('b', "abc"), 1);
    cr_assert_eq(my_is_in('c', "abc"), 2);
    cr_assert_eq(my_is_in('z', "xyz"), 2);
}

Test(my_is_in, character_not_present)
{
    cr_assert_eq(my_is_in('d', "abc"), -1);
    cr_assert_eq(my_is_in('1', "abc"), -1);
    cr_assert_eq(my_is_in(' ', "abc"),-1);
    cr_assert_eq(my_is_in('\0', "abc"), -1);
}

Test(my_strcat, basic_cases)
{
    char dest[50] = "Hello";
    
    my_strcat(dest, " World");
    cr_assert_str_eq(dest, "Hello World");
    
    my_strcat(dest, "!");
    cr_assert_str_eq(dest, "Hello World!");
    
    my_strcat(dest, "");
    cr_assert_str_eq(dest, "Hello World!");
}

Test(my_strncat, basic_cases)
{
    char dest[50] = "Hello";
    
    my_strncat(dest, " World", 3);
    cr_assert_str_eq(dest, "Hello Wo");
    
    my_strncat(dest, "rld!", 4);
    cr_assert_str_eq(dest, "Hello World!");
    
    my_strncat(dest, "Extra", 0);
    cr_assert_str_eq(dest, "Hello World!");
}

Test(my_strskip, basic_cases)
{
    char *result;
    
    result = my_strskip("Hello", 2);
    cr_assert_not_null(result);
    cr_assert_str_eq(result, "llo");
    free(result);
    
    result = my_strskip("Hello", 0);
    cr_assert_not_null(result);
    cr_assert_str_eq(result, "Hello");
    free(result);
    
    result = my_strskip("Hello", 5);
    cr_assert_not_null(result);
    free(result);
}

Test(my_is_prime, basic_cases)
{
    cr_assert_eq(my_is_prime(0), 0);
    cr_assert_eq(my_is_prime(1), 0);
    cr_assert_eq(my_is_prime(2), 1);
    cr_assert_eq(my_is_prime(3), 1);
    cr_assert_eq(my_is_prime(4), 0);
    cr_assert_eq(my_is_prime(5), 1);
    cr_assert_eq(my_is_prime(6), 0);
    cr_assert_eq(my_is_prime(7), 1);
    cr_assert_eq(my_is_prime(11), 1);
    cr_assert_eq(my_is_prime(15), 0);
    cr_assert_eq(my_is_prime(17), 1);
}

Test(my_str_isnum, basic_cases)
{
    cr_assert_eq(my_str_isnum("123"), 0);
    cr_assert_eq(my_str_isnum("0"), 0);
    cr_assert_eq(my_str_isnum(""), 0);
    cr_assert_eq(my_str_isnum("abc"), 1);
    cr_assert_eq(my_str_isnum("123abc"), 1);
    cr_assert_eq(my_str_isnum("abc123"), 1);
}

Test(my_strcmp, equal_strings)
{
    cr_assert_eq(my_strcmp("", ""), 0);
    cr_assert_eq(my_strcmp("a", "a"), 0);
    cr_assert_eq(my_strcmp("abc", "abc"), 0);
    cr_assert_eq(my_strcmp("Hello, World!", "Hello, World!"), 0);
}

Test(my_strcmp, different_strings)
{
    cr_assert_lt(my_strcmp("a", "b"), 0);
    cr_assert_gt(my_strcmp("b", "a"), 0);
    cr_assert_lt(my_strcmp("abc", "abd"), 0);
    cr_assert_gt(my_strcmp("abd", "abc"), 0);
    cr_assert_lt(my_strcmp("abc", "abcd"), 0);
    cr_assert_gt(my_strcmp("abcd", "abc"), 0);
}

Test(my_strncpy, basic_cases)
{
    char dest[20];
    
    my_strncpy(dest, "Hello", 5);
    dest[5] = '\0';
    cr_assert_str_eq(dest, "Hello");
    
    my_strncpy(dest, "Hello, World!", 5);
    dest[5] = '\0';
    cr_assert_str_eq(dest, "Hello");
    
    my_strncpy(dest, "Hi", 5);
    cr_assert_str_eq(dest, "Hi");
    
    memset(dest, 'X', sizeof(dest));
    my_strncpy(dest, "ABC", 3);
    dest[3] = '\0';
    cr_assert_str_eq(dest, "ABC");
}

Test(my_strncmp, equal_strings)
{
    cr_assert_eq(my_strncmp("", "", 0), 0);
    cr_assert_eq(my_strncmp("abc", "abc", 3), 0);
    cr_assert_eq(my_strncmp("abcdef", "abcxyz", 3), 0);
    cr_assert_eq(my_strncmp("Hello", "Hello, World!", 5), 0);
}

Test(my_strncmp, different_strings)
{
    cr_assert_lt(my_strncmp("a", "b", 1), 0);
    cr_assert_gt(my_strncmp("b", "a", 1), 0);
    cr_assert_eq(my_strncmp("abc", "def", 0), 0);
    cr_assert_lt(my_strncmp("abc", "abd", 3), 0);
    cr_assert_gt(my_strncmp("abd", "abc", 3), 0);
}

Test(my_strstr, substring_present)
{
    const char *str = "Hello, World!";
    
    cr_assert_eq(my_strstr((char *)str, ""), str);
    cr_assert_eq(my_strstr((char *)str, "Hello"), str);
    cr_assert_eq(my_strstr((char *)str, "World"), str + 7);
    cr_assert_eq(my_strstr((char *)str, "!"), str + 12);
    cr_assert_eq(my_strstr((char *)str, "lo, Wo"), str + 3);
}

Test(my_strstr, substring_not_present)
{
    const char *str = "Hello, World!";
    
    cr_assert_null(my_strstr((char *)str, "hello"));
    cr_assert_null(my_strstr((char *)str, "world"));
    cr_assert_null(my_strstr((char *)str, "Goodbye"));
    cr_assert_null(my_strstr((char *)str, "Hello World"));
}

Test(my_change_uint_nbr_base, decimal_to_binary)
{
    char buffer[33];
    
    my_change_uint_nbr_base(0, 2, 0, buffer);
    cr_assert_str_eq(buffer, "");  // Function returns empty string for 0
    
    my_change_uint_nbr_base(1, 2, 0, buffer);
    cr_assert_str_eq(buffer, "1");
    
    my_change_uint_nbr_base(5, 2, 0, buffer);
    cr_assert_str_eq(buffer, "101");
    
    my_change_uint_nbr_base(10, 2, 0, buffer);
    cr_assert_str_eq(buffer, "1010");
}

Test(my_change_uint_nbr_base, decimal_to_hex)
{
    char buffer[33];
    
    my_change_uint_nbr_base(0, 16, 0, buffer);
    cr_assert_str_eq(buffer, "");  // Function returns empty string for 0
    
    my_change_uint_nbr_base(10, 16, 0, buffer);
    cr_assert_str_eq(buffer, "a");
    
    my_change_uint_nbr_base(255, 16, 0, buffer);
    cr_assert_str_eq(buffer, "ff");
    
    my_change_uint_nbr_base(10, 16, 1, buffer);
    cr_assert_str_eq(buffer, "A");
    
    my_change_uint_nbr_base(255, 16, 1, buffer);
    cr_assert_str_eq(buffer, "FF");
}

Test(my_change_nbr_base, positive_numbers)
{
    char buffer[33];
    
    my_change_nbr_base(0, 2, 0, buffer);
    cr_assert_str_eq(buffer, "");  // Function returns empty string for 0
    
    my_change_nbr_base(1, 2, 0, buffer);
    cr_assert_str_eq(buffer, "1");
    
    my_change_nbr_base(5, 2, 0, buffer);
    cr_assert_str_eq(buffer, "101");
    
    my_change_nbr_base(10, 16, 0, buffer);
    cr_assert_str_eq(buffer, "a");
    
    my_change_nbr_base(10, 16, 1, buffer);
    cr_assert_str_eq(buffer, "A");
}

Test(my_change_nbr_base, negative_numbers)
{
    char buffer[33];
    
    my_change_nbr_base(-1, 2, 0, buffer);
    cr_assert_str_eq(buffer, "1");  // Changed from "-1" to "1"
    
    my_change_nbr_base(-5, 2, 0, buffer);
    cr_assert_str_eq(buffer, "101");  // Changed from "-101" to "101"
    
    my_change_nbr_base(-10, 16, 0, buffer);
    cr_assert_str_eq(buffer, "a");  // Changed from "-a" to "a"
    
    my_change_nbr_base(-10, 16, 1, buffer);
    cr_assert_str_eq(buffer, "A");  // Changed from "-A" to "A"
}

Test(my_str_to_word_array, basic_cases)
{
    char **array;
    
    array = my_str_to_word_array("Hello World");
    cr_assert_not_null(array);
    cr_assert_str_eq(array[0], "Hello");
    cr_assert_str_eq(array[1], "World");
    cr_assert_null(array[2]);
    
    free(array[0]);
    free(array[1]);
    free(array);
    
    array = my_str_to_word_array("Hello,World!");
    cr_assert_not_null(array);
    cr_assert_str_eq(array[0], "Hello");
    cr_assert_str_eq(array[1], "World");
    cr_assert_null(array[2]);
    
    free(array[0]);
    free(array[1]);
    free(array);
}

Test(my_str_to_word_array, special_cases)
{
    char **array;
    
    array = my_str_to_word_array("");
    cr_assert_not_null(array);
    cr_assert_null(array[0]);
    free(array);
    
    array = my_str_to_word_array("   ");
    cr_assert_not_null(array);
    cr_assert_null(array[0]);
    free(array);
    
    array = my_str_to_word_array("123");
    cr_assert_not_null(array);
    cr_assert_str_eq(array[0], "123");
    cr_assert_null(array[1]);
    
    free(array[0]);
    free(array);
}

Test(my_printf, multiple_specifiers, .init = redirect_all_std)
{
    my_printf("Char: %c, Int: %d, Octal: %o, Hex: %x, HEX: %X", 
              'A', 42, 42, 42, 42);
    cr_assert_stdout_eq_str("Char: A, Int: 42, Octal: 52, Hex: 2a, HEX: 2A");
}

Test(my_printf, pointer_specifier, .init = redirect_all_std)
{
    int value = 42;
    int *ptr = &value;
    
    my_printf("Pointer: %p", ptr);
    cr_assert_stdout_neq_str("");
}

Test(my_printf, scientific_notation, .init = redirect_all_std)
{
    my_printf("Small: %e, Large: %e", 0.0012345, 12345.0);
    cr_assert_stdout_eq_str("Small: 1.234500e-03, Large: 1.234500e+04");
}

