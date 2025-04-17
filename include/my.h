/*
** EPITECH PROJECT, 2024
** myH
** File description:
** description
*/

#include <stdarg.h>

#ifndef MY_
    #define MY_

void my_putchar(char);
int my_isneg(int);
int my_put_nbr(int);
void my_swap(int *, int *);
void my_putstr(char const *);
int my_strlen(char const *);
int my_getnbr(char const *);
int my_sort_int_array(int *, int);
int my_compute_power_rec(int, int);
int my_compute_square_root(int);
int my_is_prime(int);
int my_find_prime_sup(int);
char *my_strcpy(char *, char const *);
char *my_strncpy(char *, char const *, int);
char *my_revstr(char *);
char *my_strstr(char *, char const *);
int my_strcmp(char const *, char const *);
int my_strncmp(char const *, char const *, int);
char *my_strupcase(char *);
char *my_strlowcase(char *);
char *my_strcapitalize(char *);
int my_str_isalpha(char const *);
int my_str_isnum(char const *);
int my_str_islower(char const *);
int my_str_isupper(char const *);
int my_str_isprintable(char const *);
int my_showstr(char const *);
int my_showmem(char const *, int);
char *my_strcat(char *, char const *);
char *my_strncat(char *, char const *, int);
int my_printf(char *, ...);
int process_percent(va_list args, char *strf, int *i, int *nb);
int count_digit(int);
void spe_s(va_list args, int *nb);
void spe_i(va_list args, int *nb);
void spe_c(va_list args, int *nb);
void spe_percent(va_list args, int *nb);
char *my_change_nbr_base(int, int, int, char *);
int my_concat_nbr(int, int);
void my_int_to_str(int, char *);
int my_str_to_int(char *);
void spe_o(va_list args, int *nb);
void spe_u(va_list args, int *nb);
int my_put_unsigned_nbr(unsigned int);
int count_digit_unsigned(unsigned int);
void spe_x(va_list args, int *nb);
int change_base_upper(int, int, int, char *);
int change_base_lower(int, int, int, char *);
void spe_x_upper(va_list args, int *nb);
char *my_change_uint_nbr_base(unsigned int, int, int, char *);
int change_base_upper_u(int, unsigned int, unsigned int, char *);
int change_base_lower_u(int, unsigned int, unsigned int, char *);
void spe_n(va_list args, int *nb);
void spe_p(va_list args, int *nb);
char *my_change_ull_nbr_base(unsigned long long, int, char *);
int calc_lw_ull(int, unsigned long long, unsigned long long, char *);
void spe_f(va_list args, int *nb);
void my_put_float(float);
void spe_e(va_list args, int *nb);
void spe_e_upper(va_list args, int *nb);
void spe_e_power(int, int);
char *process_float_end(char *, float, int *);
int round_up(char *);
float my_formate_float_to_scn(float, int *);
char *my_strskip(char const *, int);
int my_is_in(char, char *);
char *my_strdup(const char *);
void my_putchar_error(char c);
void my_perror(const char *str);
char **my_str_to_word_array(char const *str);
int my_isdigit(char c);
int my_isspace(char c);

#endif
