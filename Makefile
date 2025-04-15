##
## EPITECH PROJECT, 2024
## 42sh
## File description:
## Makefile
##

NAME    = mysh

TESTNAME = unit_tests

LIB     = -L./lib/my -lmy

SRC     =   src/main.c \
            src/shell.c \
            src/args.c \
            src/linked_list.c \
            src/execute.c \
            src/execute_pipe.c \
            src/builtin.c \
            src/unsetenv.c \
            src/redirection/redirection.c \
            src/path_manager.c

SRC_TEST = tests/test.c

all: libmy.a $(NAME)

$(NAME):
	@gcc -o $(NAME) $(SRC) -Iinclude $(LIB)

libmy.a:
	@make -C lib/my/

clean:
	@make clean -C lib/my/
	@rm -rf *.gcda *.gcno

fclean: clean
	@make fclean -C lib/my/
	@rm -rf libmy.a
	@rm -rf $(TESTNAME)
	@rm -rf $(NAME)
	@rm -rf a.out
	@rm -rf coding-style-reports.log

re: fclean all

unit_tests: libmy.a
	@gcc -o $(TESTNAME) $(SRC_TEST) --coverage -lcriterion $(LIB)

tests_run: unit_tests
	@./$(TESTNAME)
	@gcovr -r . --branches --sort-uncovered --print-summary --exclude tests

push_branch:
	@sh -c 'read -p "Nom de la branche à push : " branch; \
	git push origin "$$branch"'

branch:
	@sh -c 'read -p "Nom de la nouvelle branche : " name; \
	git checkout -b "$$name"'

push:
	@sh -c 'read -p "Entrez votre message de commit : " msg; \
	~/my_scripts/push_that.sh "$$msg"'

merge-branch:
	@git checkout main && \
	git pull origin main && \
	git merge --no-ff $(shell git branch --show-current) -m "merge $(shell git branch --show-current) into main" && \
	git push origin main

update-from-main:
	@git checkout $(shell git branch --show-current) && \
	git fetch origin && \
	git merge origin/main -m "merge main into $(shell git branch --show-current)"
