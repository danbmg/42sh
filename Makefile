##
## EPITECH PROJECT, 2024
## main makefile
## File description:
## description
##

NAME	=	mysh

##TESTNAME	=	results

##ZONE	=	tests/test_rush3.c

LIB	=	-L./lib/my -lmy

SRC	=	src/main.c	\
		src/shell.c	\
		src/args.c	\
		src/linked_list.c	\
		src/execute.c	\
		src/execute_pipe.c	\
		src/builtin.c	\
		src/unsetenv.c	\
		src/redirection/redirection.c	\
		src/path_manager.c

all	:	libmy.a $(NAME)

$(NAME)	:
		gcc -o $(NAME) $(SRC) -L. -lmy

libmy.a	:
		make -C lib/my/

clean	:
		make clean -C lib/my/
		rm -rf *.gcda
		rm -rf *.gcno

fclean	:	clean
		make fclean -C lib/my/
		rm -rf libmy.a
		rm -rf $(TESTNAME)
		rm -rf $(NAME)
		rm -rf a.out

re	:	fclean all

#unit_tests	:	fclean libmy.a
#		gcc -o $(TESTNAME) rush3.c $(ZONE) --coverage -lcriterion $(LIB)

#tests_run	:	unit_tests
#		./$(TESTNAME)
