##
## EPITECH PROJECT, 2024
## 42sh
## File description:
## Makefile
##

NAME    = 42sh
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
			src/builtin_cd.c	\
			src/print_history.c	\
			src/logic_commands.c	\
			src/history.c	\
			src/verif_logical_command.c	\
            src/redirection/redirection.c \
            src/path_manager.c	\
			src/magic_quotes.c	\
			src/locale_var/set_unset.c

SRC_TEST = tests/test.c

all: libmy.a $(NAME)

$(NAME):
	@gcc -o $(NAME) $(SRC) -Iinclude $(LIB)

libmy.a:
	@make -C lib/my/
	@cp lib/my/libmy.a .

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

shell_tests_failures: all
	@echo "Running shell tests and identifying failures..."
	@mkdir -p /tmp/test_results
	@cd tests && bash ./tester.sh > /tmp/test_results/output.log
	@echo "\n=== FAILING TESTS ==="
	@grep ": KO" /tmp/test_results/output.log || \
		echo "All tests pasSsed successfully!"
	@echo "Failed: $$(grep -c ": KO" /tmp/test_results/output.log)"
	@echo "\nDetailed failure information in /tmp/test_results/output.log"

shell_tests_all: all
	@echo "Running all shell tests..."
	@mkdir -p /tmp/test_results
	@cd tests && bash ./tester.sh > /tmp/test_results/all_tests.log
	@echo "\n=== ALL TEST RESULTS ==="
	@cat /tmp/test_results/all_tests.log

	@echo "\n=== TEST SUMMARY ==="
	@passed=$$(grep -c ": OK" /tmp/test_results/all_tests.log); \
	failed=$$(grep -c ": KO" /tmp/test_results/all_tests.log); \
	echo "Passed: $$passed"; \
	echo "Failed: $$failed"; \
	if [ "$$failed" -gt 0 ]; then \
		exit 1; \
	fi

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
	git merge --no-ff $(shell git branch --show-current) -m \
		"merge $(shell git branch --show-current) into main" && \
	git push origin main

update-from-main:
	@git checkout $(shell git branch --show-current) && \
	git fetch origin && \
	git merge origin/main -m \
		"merge main into $(shell git branch --show-current)"

tests_run:
	$(MAKE) -C lib/my coverage
	cp lib/my/libmy.a .
	gcc -o $(TESTNAME) $(SRC_TEST) --coverage -lcriterion $(LIB)
	./$(TESTNAME)
	gcovr -r . --branches --sort-uncovered --print-summary --exclude tests
