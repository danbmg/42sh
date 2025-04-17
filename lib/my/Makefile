##
## EPITECH PROJECT, 2024
## makefile
## File description:
## description
##

NAME	=	libmy.a

SRC	=	main.c \
		my_str_isnum.c	\
		my_compute_power_rec.c \
		my_str_isprintable.c \
		my_compute_square_root.c \
		my_str_isupper.c \
		my_find_prime_sup.c \
		my_strlen.c \
		my_getnbr.c \
		my_strchr.c	\
		my_strlowcase.c \
		my_isneg.c \
		my_strncat.c \
		my_is_prime.c \
		my_strncmp.c \
		my_putchar.c \
		my_strncpy.c \
		my_put_nbr.c \
		my_strstr.c \
		my_putstr.c \
		my_strupcase.c \
		my_revstr.c \
		my_swap.c \
		my_showmem.c \
		my_showstr.c \
		my_sort_int_array.c \
		my_strcapitalize.c \
		my_strcat.c \
		my_strcmp.c \
		my_strcpy.c \
		my_str_isalpha.c \
		my_str_islower.c \
		my_printf.c \
		store_specifiers.c \
		count_digit.c \
		my_change_nbr_base.c \
		my_concat_nbr.c \
		my_int_to_str.c \
		my_str_to_int.c \
		my_put_unsigned_nbr.c \
		count_digit_unsigned.c \
		store_specifiers_2.c \
		my_change_uint_nbr_base.c \
		my_change_ull_nbr_base.c \
		my_put_float.c \
		store_specifiers_3.c \
		my_strskip.c \
		my_is_in.c	\
		my_strdup.c	\
		my_isdigit_isspace.c	\
		my_perror.c \
		my_str_to_word_array.c

OBJS	=	$(SRC:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rc $(NAME) $(OBJS)
	# (no cp, no rm here)

clean:
	rm -rf $(OBJS)

fclean: clean
	rm -rf $(NAME) a.out
	rm -rf coding-style-reports.log
	rm -rf *.gcda *.gcno
	rm -rf *.gcov

re: fclean all

coverage: CFLAGS += --coverage
coverage: clean $(OBJS)
	ar rc $(NAME) $(OBJS)
	ranlib $(NAME)
