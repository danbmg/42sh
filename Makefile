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
            src/redirection/redirection.c \
            src/path_manager.c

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
	@make -C lib/my/ fclean
	@rm -rf $(TESTNAME)
	@rm -rf $(NAME)
	@rm -rf a.out
	@rm -rf coding-style-reports.log
	@rm -rf *.gcda *.gcno
	@rm -rf *.gcov
	@rm -rf unit_tests*

re: fclean all

shell_tests_failures: all
	@echo "Running shell tests and identifying failures..."
	@mkdir -p /tmp/test_results
	@cd tests && \
	./tester.sh > /tmp/test_results/output.log
	@echo "\n=== FAILING TESTS ==="
	@grep ": KO" /tmp/test_results/output.log || \
		echo "All tests passed successfully!"
	@echo "Failed: $$(grep -c ": KO" /tmp/test_results/all_tests.log)"
	@echo "\nDetailed failure information available in " \
		"/tmp/test_results/output.log"

shell_tests_all: all
	@echo "Running all shell tests..."
	@mkdir -p /tmp/test_results
	@cd tests ; ./tester.sh > /tmp/test_results/all_tests.log
	@echo "\n=== ALL TEST RESULTS ==="
	@cat /tmp/test_results/all_tests.log
	@echo "\n=== TEST SUMMARY ==="
	@echo "Passed: $$(grep -c ": OK" /tmp/test_results/all_tests.log)"
	@echo "Failed: $$(grep -c ": KO" /tmp/test_results/all_tests.log)"
	@echo "\nDetailed results saved in /tmp/test_results/all_tests.log"
	@failed=$$(grep -c ": KO" /tmp/test_results/all_tests.log); \
	if [ "$$failed" -gt 0 ]; then \
		echo "$$failed test(s) failed."; \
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
