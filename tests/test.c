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

void redirect_all_std(void)
{
    cr_redirect_stdout();
    cr_redirect_stderr();
}

Test(my_printf, simple_string, .init = redirect_all_std)
{
    int nb = 21;
    char *prenom = "emma";

    my_printf("j'aime %%%s%% pendant %d ans !", prenom, nb);
    cr_assert_stdout_eq_str("j'aime %emma% pendant 21 ans !");
}

Test(my_printf, simple_strin, .init = redirect_all_std)
{
    int nb = -21;
	int nb2 = 15;
    char *str = "emma";

    my_printf("%x %X %o %u", 10, nb, nb, nb);
    cr_assert_stdout_eq_str("a FFFFFFEB 37777777753 4294967275");
}

Test(my_printf, simple_stri, .init = redirect_all_std)
{
    int nb = -21;
    double nb2 = 2.345;

    my_printf("%f %e",nb2, nb2);
    cr_assert_stdout_eq_str("2.345000 2.345000e+00");
}

Test(my_strdup, null_string, .init = redirect_all_std)
{
    char *str = my_strdup("");

    cr_assert_not_null(str);
    cr_assert_str_empty(str);
}

Test(my_strdup, regular_string, .init = redirect_all_std)
{
    char *src = "Hello, World!";
    char *str = my_strdup(src);

    cr_assert_not_null(str);
    cr_assert_str_eq(str, src);
}

Test(my_strdup, single_character, .init = redirect_all_std)
{
    char *src = "A";
    char *str = my_strdup(src);

    cr_assert_not_null(str);
    cr_assert_str_eq(str, src);
}

Test(my_strdup, large_string, .init = redirect_all_std)
{
    char src[1000];
    memset(src, 'A', 999);
    src[999] = '\0';
    char *str = my_strdup(src);

    cr_assert_not_null(str);
    cr_assert_str_eq(str, src);
}

Test(my_strcpy, copy_empty_string, .init = redirect_all_std)
{
    char dest[1];
    char *src = "";

    my_strcpy(dest, src);
    cr_assert_str_empty(dest);
}

Test(my_strcpy, copy_regular_string, .init = redirect_all_std)
{
    char dest[50];
    char *src = "Hello, World!";

    my_strcpy(dest, src);
    cr_assert_str_eq(dest, src);
}

Test(my_strcpy, copy_single_character, .init = redirect_all_std)
{
    char dest[2];
    char *src = "A";

    my_strcpy(dest, src);
    cr_assert_str_eq(dest, src);
}

Test(my_strcpy, copy_large_string, .init = redirect_all_std)
{
    char dest[1000];
    char src[1000];

    memset(src, 'B', 999);
    src[999] = '\0';
    my_strcpy(dest, src);
    cr_assert_str_eq(dest, src);
}

Test(my_find_prime_sup, prime_number, .init = redirect_all_std)
{
    cr_assert_eq(my_find_prime_sup(5), 5);
}

Test(my_find_prime_sup, composite_number, .init = redirect_all_std)
{
    cr_assert_eq(my_find_prime_sup(6), 7);
}

Test(my_find_prime_sup, number_less_than_two, .init = redirect_all_std)
{
    cr_assert_eq(my_find_prime_sup(0), 2);
    cr_assert_eq(my_find_prime_sup(1), 2);
}

Test(my_find_prime_sup, large_prime, .init = redirect_all_std)
{
    cr_assert_eq(my_find_prime_sup(29), 29);
}

Test(my_find_prime_sup, large_composite, .init = redirect_all_std)
{
    cr_assert_eq(my_find_prime_sup(30), 31);
}

Test(my_isneg, positive_number, .init = redirect_all_std)
{
    my_isneg(10);
    cr_assert_stdout_eq_str("P");
}

Test(my_isneg, negative_number, .init = redirect_all_std)
{
    my_isneg(-10);
    cr_assert_stdout_eq_str("N");
}

Test(my_isneg, zero, .init = redirect_all_std)
{
    my_isneg(0);
    cr_assert_stdout_eq_str("P");
}

Test(my_strcat, concatenate_empty_string, .init = redirect_all_std)
{
    char dest[50] = "Hello";
    char *src = "";

    my_strcat(dest, src);
    cr_assert_str_eq(dest, "Hello");
}

Test(my_strcat, concatenate_regular_string, .init = redirect_all_std)
{
    char dest[50] = "Hello";
    char *src = " World!";

    my_strcat(dest, src);
    cr_assert_str_eq(dest, "Hello World!");
}

Test(my_strcat, concatenate_with_empty_dest, .init = redirect_all_std)
{
    char dest[50] = "";
    char *src = "World!";

    my_strcat(dest, src);
    cr_assert_str_eq(dest, "World!");
}

Test(my_strcat, concatenate_two_empty_strings, .init = redirect_all_std)
{
    char dest[50] = "";
    char *src = "";

    my_strcat(dest, src);
    cr_assert_str_empty(dest);
}

Test(my_strncat, concatenate_empty_src, .init = redirect_all_std)
{
    char dest[50] = "Hello";
    char *src = "";

    my_strncat(dest, src, 5);
    cr_assert_str_eq(dest, "Hello");
}

Test(my_strncat, concatenate_less_than_nb, .init = redirect_all_std)
{
    char dest[50] = "Hello";
    char *src = " World!";

    my_strncat(dest, src, 3);
    cr_assert_str_eq(dest, "Hello Wo");
}

Test(my_strncat, concatenate_more_than_src_length, .init = redirect_all_std)
{
    char dest[50] = "Hello";
    char *src = " World!";

    my_strncat(dest, src, 10);
    cr_assert_str_eq(dest, "Hello World!");
}

Test(my_strncat, concatenate_with_empty_dest, .init = redirect_all_std)
{
    char dest[50] = "";
    char *src = "World!";

    my_strncat(dest, src, 3);
    cr_assert_str_eq(dest, "Wor");
}

Test(my_strncat, concatenate_zero_chars, .init = redirect_all_std)
{
    char dest[50] = "Hello";
    char *src = " World!";

    my_strncat(dest, src, 0);
    cr_assert_str_eq(dest, "Hello");
}


Test(my_compute_power_rec, power_of_zero, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(5, 0), 1);
}

Test(my_compute_power_rec, power_of_positive_number, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(2, 3), 8);
}

Test(my_compute_power_rec, power_of_negative_number, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(-2, 3), -8);
}

Test(my_compute_power_rec, power_of_one, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(1, 100), 1);
}

Test(my_compute_power_rec, power_of_negative_exponent, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(2, -3), 0);
}

Test(my_compute_power_rec, power_of_zero_base, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(0, 5), 0);
}

Test(my_compute_power_rec, power_of_zero_negative_exponent, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_rec(0, -1), 0);
}

Test(my_revstr, empty_string, .init = redirect_all_std)
{
    char str[] = "";
    cr_assert_str_eq(my_revstr(str), "");
}

Test(my_revstr, single_character, .init = redirect_all_std)
{
    char str[] = "a";
    cr_assert_str_eq(my_revstr(str), "a");
}

Test(my_revstr, two_characters, .init = redirect_all_std)
{
    char str[] = "ab";
    cr_assert_str_eq(my_revstr(str), "ba");
}

Test(my_revstr, multiple_characters, .init = redirect_all_std)
{
    char str[] = "abcdef";
    cr_assert_str_eq(my_revstr(str), "fedcba");
}

Test(my_revstr, palindrome, .init = redirect_all_std)
{
    char str[] = "racecar";
    cr_assert_str_eq(my_revstr(str), "racecar");
}

Test(my_revstr, with_spaces, .init = redirect_all_std)
{
    char str[] = "hello world";
    cr_assert_str_eq(my_revstr(str), "dlrow olleh");
}

Test(my_compute_square_root, perfect_square, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_square_root(4), 2);
    cr_assert_eq(my_compute_square_root(9), 3);
    cr_assert_eq(my_compute_square_root(16), 4);
}

Test(my_compute_square_root, not_perfect_square, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_square_root(5), 0);
    cr_assert_eq(my_compute_square_root(7), 0);
    cr_assert_eq(my_compute_square_root(10), 0);
}

Test(my_compute_square_root, zero, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_square_root(0), 0);
}

Test(my_compute_square_root, negative_number, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_square_root(-4), 0);
    cr_assert_eq(my_compute_square_root(-1), 0);
}

Test(my_strncpy, copy_more_than_length, .init = redirect_all_std)
{
    char dest[10];
    char *src = "Hello";

    my_strncpy(dest, src, 8);
    cr_assert_str_eq(dest, "Hello");
    cr_assert_eq(dest[7], '\0');
}

Test(my_strncpy, copy_empty_string, .init = redirect_all_std)
{
    char dest[10];
    char *src = "";

    my_strncpy(dest, src, 5);
    cr_assert_str_eq(dest, "");
}

Test(my_strncpy, n_is_zero, .init = redirect_all_std)
{
    char dest[10] = "Hello";
    char *src = "World";

    my_strncpy(dest, src, 0);
    cr_assert_str_eq(dest, "Hello");
}

Test(my_compute_power_it, positive_exponent, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_it(2, 3), 8);
    cr_assert_eq(my_compute_power_it(5, 4), 625);
    cr_assert_eq(my_compute_power_it(3, 2), 9);
}

Test(my_compute_power_it, zero_exponent, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_it(10, 0), 1);
    cr_assert_eq(my_compute_power_it(0, 0), 1);
    cr_assert_eq(my_compute_power_it(-5, 0), 1);
}

Test(my_compute_power_it, negative_exponent, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_it(2, -3), 0);
    cr_assert_eq(my_compute_power_it(5, -2), 0);
    cr_assert_eq(my_compute_power_it(-3, -1), 0);
}

Test(my_compute_power_it, base_zero, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_it(0, 2), 0);
    cr_assert_eq(my_compute_power_it(0, 3), 0);
}

Test(my_compute_power_it, base_one, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_it(1, 5), 1);
    cr_assert_eq(my_compute_power_it(1, 100), 1);
}

Test(my_compute_power_it, large_exponent, .init = redirect_all_std)
{
    cr_assert_eq(my_compute_power_it(2, 10), 1024);
}

Test(my_strcmp, equal_strings)
{
    cr_assert_eq(my_strcmp("hello", "hello"), 0);
    cr_assert_eq(my_strcmp("", ""), 0);
}

Test(my_strcmp, s1_less_than_s2)
{
    cr_assert_lt(my_strcmp("abc", "abd"), 0);
    cr_assert_lt(my_strcmp("a", "b"), 0);
    cr_assert_lt(my_strcmp("hello", "helloo"), 0);
}

Test(my_strcmp, s1_greater_than_s2)
{
    cr_assert_gt(my_strcmp("abd", "abc"), 0);
    cr_assert_gt(my_strcmp("b", "a"), 0);
    cr_assert_gt(my_strcmp("helloo", "hello"), 0);
}

Test(my_strcmp, empty_and_non_empty_strings)
{
    cr_assert_lt(my_strcmp("", "abc"), 0);
    cr_assert_gt(my_strcmp("abc", ""), 0);
}

Test(my_compute_factorial_rec, valid_factorial)
{
    cr_assert_eq(my_compute_factorial_rec(0), 1);
    cr_assert_eq(my_compute_factorial_rec(1), 1);
    cr_assert_eq(my_compute_factorial_rec(5), 120);
    cr_assert_eq(my_compute_factorial_rec(10), 3628800);
}

Test(my_compute_factorial_rec, negative_input)
{
    cr_assert_eq(my_compute_factorial_rec(-5), 0);
    cr_assert_eq(my_compute_factorial_rec(-1), 0);
}

Test(my_compute_factorial_rec, above_limit_input)
{
    cr_assert_eq(my_compute_factorial_rec(13), 0);
    cr_assert_eq(my_compute_factorial_rec(20), 0);
}

Test(my_compute_factorial_rec, boundary_case)
{
    cr_assert_eq(my_compute_factorial_rec(12), 479001600);
}

Test(my_strupcase, all_lowercase)
{
    char str[] = "hello";
    cr_assert_str_eq(my_strupcase(str), "HELLO");
}

Test(my_strupcase, mixed_case)
{
    char str[] = "HeLLo WoRld";
    cr_assert_str_eq(my_strupcase(str), "HELLO WORLD");
}

Test(my_strupcase, all_uppercase)
{
    char str[] = "HELLO";
    cr_assert_str_eq(my_strupcase(str), "HELLO");
}

Test(my_strupcase, numbers_and_symbols)
{
    char str[] = "123 hello! @world";
    cr_assert_str_eq(my_strupcase(str), "123 HELLO! @WORLD");
}

Test(my_strupcase, empty_string)
{
    char str[] = "";
    cr_assert_str_eq(my_strupcase(str), "");
}

Test(my_strlowcase, all_uppercase)
{
    char str[] = "HELLO";
    cr_assert_str_eq(my_strlowcase(str), "hello");
}

Test(my_strlowcase, mixed_case)
{
    char str[] = "HeLLo WoRld";
    cr_assert_str_eq(my_strlowcase(str), "hello world");
}

Test(my_strlowcase, all_lowercase)
{
    char str[] = "hello";
    cr_assert_str_eq(my_strlowcase(str), "hello");
}

Test(my_strlowcase, numbers_and_symbols)
{
    char str[] = "123 HELLO! @WORLD";
    cr_assert_str_eq(my_strlowcase(str), "123 hello! @world");
}

Test(my_strlowcase, empty_string)
{
    char str[] = "";
    cr_assert_str_eq(my_strlowcase(str), "");
}


Test(my_strcapitalize, capitalizes_after_space)
{
    char str[] = "hello world";
    cr_assert_str_eq(my_strcapitalize(str), "hello World");
}

Test(my_strcapitalize, does_not_capitalize_after_symbol)
{
    char str[] = "hello,world";
    cr_assert_str_eq(my_strcapitalize(str), "hello,world");
}

Test(my_strcapitalize, empty_string)
{
    char str[] = "";
    cr_assert_str_eq(my_strcapitalize(str), "");
}

Test(my_strncmp, identical_strings)
{
    cr_assert_eq(my_strncmp("hello", "hello", 5), 0);
}

Test(my_strncmp, identical_prefix_different_length)
{
    cr_assert_eq(my_strncmp("hello", "hello world", 5), 0);
}

Test(my_strncmp, different_strings)
{
    cr_assert_lt(my_strncmp("hello", "hellp", 5), 0);
    cr_assert_gt(my_strncmp("hellp", "hello", 5), 0);
}

Test(my_strncmp, partial_comparison)
{
    cr_assert_eq(my_strncmp("hello", "hellp", 4), 0);
}

Test(my_strncmp, shorter_string_length_than_n)
{
    cr_assert_lt(my_strncmp("hell", "hello", 5), 0);
    cr_assert_gt(my_strncmp("hello", "hell", 5), 0);
}

Test(my_strncmp, empty_strings)
{
    cr_assert_eq(my_strncmp("", "", 5), 0);
}

Test(my_strncmp, n_is_zero)
{
    cr_assert_eq(my_strncmp("hello", "world", 0), 0);
}

Test(my_put_nbr_for_pointer, zero_case, .init = redirect_all_std)
{
    my_put_nbr_for_pointer(0, 10);
    cr_assert_stdout_eq_str("0");
}

Test(my_put_nbr_for_pointer, positive_number_base_10, .init = redirect_all_std)
{
    my_put_nbr_for_pointer(123, 10);
    cr_assert_stdout_eq_str("123");
}

Test(my_put_nbr_for_pointer, positive_number_base_16, .init = redirect_all_std)
{
    my_put_nbr_for_pointer(255, 16);
    cr_assert_stdout_eq_str("ff");
}

Test(my_str_to_word_array, simple_case, .init = redirect_all_std)
{
    char const *input = "Hello world!";
    char **result = my_str_to_word_array(input);
    
    cr_assert_str_eq(result[0], "Hello");
    cr_assert_str_eq(result[1], "world");
    cr_assert_eq(result[2], NULL);
    free(result[0]);
    free(result[1]);
    free(result);
}

Test(my_str_to_word_array, case_with_numbers, .init = redirect_all_std)
{
    char const *input = "Test123 example456!";
    char **result = my_str_to_word_array(input);

    cr_assert_str_eq(result[0], "Test123");
    cr_assert_str_eq(result[1], "example456");
    cr_assert_eq(result[2], NULL);
    free(result[0]);
    free(result[1]);
    free(result);
}

Test(my_str_to_word_array, empty_string, .init = redirect_all_std)
{
    char const *input = "";
    char **result = my_str_to_word_array(input);

    cr_assert_eq(result[0], NULL);
    free(result);
}

Test(my_str_to_word_array, special_characters, .init = redirect_all_std)
{
    char const *input = "Hello, world! How are you?";
    char **result = my_str_to_word_array(input);

    cr_assert_str_eq(result[0], "Hello");
    cr_assert_str_eq(result[1], "world");
    cr_assert_str_eq(result[2], "How");
    cr_assert_str_eq(result[3], "are");
    cr_assert_str_eq(result[4], "you");
    cr_assert_eq(result[5], NULL);
    free(result[0]);
    free(result[1]);
    free(result[2]);
    free(result[3]);
    free(result[4]);
    free(result);
}

Test(my_str_isnum, valid_numeric_strings) {
    cr_assert_eq(my_str_isnum("123456"), 1, "Expected 1 for a valid numeric string");
    cr_assert_eq(my_str_isnum("0"), 1, "Expected 1 for a single-digit numeric string");
    cr_assert_eq(my_str_isnum("000123"), 1, "Expected 1 for a numeric string with leading zeros");
}

Test(my_str_isnum, invalid_non_numeric_strings) {
    cr_assert_eq(my_str_isnum("123a456"), 0, "Expected 0 for a string containing a letter");
    cr_assert_eq(my_str_isnum("12.34"), 0, "Expected 0 for a string containing a period");
    cr_assert_eq(my_str_isnum("123-456"), 0, "Expected 0 for a string containing a hyphen");
}

Test(my_str_isnum, empty_string) {
    cr_assert_eq(my_str_isnum(""), 1, "Expected 1 for an empty string (as there are no invalid characters)");
}

Test(my_str_isnum, null_terminated_string) {
    char str[] = "12345\0abc";
    cr_assert_eq(my_str_isnum(str), 1, "Expected 1 for a string correctly terminated with null");
}

Test(my_str_isnum, whitespace_and_numbers) {
    cr_assert_eq(my_str_isnum("123 456"), 0, "Expected 0 for a string containing spaces");
    cr_assert_eq(my_str_isnum(" 123"), 0, "Expected 0 for a string starting with a space");
    cr_assert_eq(my_str_isnum("123 "), 0, "Expected 0 for a string ending with a space");
}

Test(my_str_isnum, special_characters) {
    cr_assert_eq(my_str_isnum("123@456"), 0, "Expected 0 for a string containing special characters");
    cr_assert_eq(my_str_isnum("123#"), 0, "Expected 0 for a string ending with a special character");
}


Test(my_is_digit, valid_digits) {
    cr_assert_eq(my_is_digit('0'), 1, "Expected 1 for character '0'");
    cr_assert_eq(my_is_digit('5'), 1, "Expected 1 for character '5'");
    cr_assert_eq(my_is_digit('9'), 1, "Expected 1 for character '9'");
}

Test(my_is_digit, invalid_characters) {
    cr_assert_eq(my_is_digit('a'), 0, "Expected 0 for character 'a'");
    cr_assert_eq(my_is_digit('Z'), 0, "Expected 0 for character 'Z'");
    cr_assert_eq(my_is_digit('-'), 0, "Expected 0 for character '-'");
    cr_assert_eq(my_is_digit(' '), 0, "Expected 0 for character ' ' (space)");
    cr_assert_eq(my_is_digit('\n'), 0, "Expected 0 for newline character");
    cr_assert_eq(my_is_digit('$'), 0, "Expected 0 for character '$'");
}

Test(my_is_digit, edge_cases) {
    cr_assert_eq(my_is_digit('/'), 0, "Expected 0 for character '/' (before '0')");
    cr_assert_eq(my_is_digit(':'), 0, "Expected 0 for character ':' (after '9')");
}
