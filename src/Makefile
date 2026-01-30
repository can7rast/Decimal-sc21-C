RESET = \033[0m
GREEN = \033[32m
RED = \033[31m
YELLOW = \033[33m
CYAN = \033[36m

CFLAGS = -Wall -Werror -Wextra -std=c11
#-fprofile-arcs -ftest-coverage -I/opt/homebrew/include
SHELLNAME:=$(shell uname)
ifeq ($(SHELLNAME), Linux)
  LDFLAGS = -lcheck -lsubunit -lm
else ifeq ($(SHELLNAME), Darwin)
  LDFLAGS = -lcheck
endif

LIB = arithmetic.c compare.c float_converters.c int_convertors.c help_func.c round.c
OBJ = $(LIB:.c=.o)

all: s21_decimal.a test clean

s21_decimal.a: $(OBJ)
	@echo "$(YELLOW)Creating static library...$(RESET)"
	@ar rcs s21_decimal.a $(OBJ)
	@echo "$(GREEN)Static library created: s21_decimal.a$(RESET)"

%.o: %.c
	@echo "$(CYAN)Compiling $<...$(RESET)"
	@gcc $(CFLAGS) -c $< -o $@

test: s21_decimal.a
	@echo "$(CYAN)Running tests...$(RESET)"
	@gcc $(CFLAGS) -o test tests/*.c s21_decimal.a $(LDFLAGS)
	@./test 2>&1 | tee test_output.log

gcov_report: CFLAGS += -coverage
gcov_report: clean test
	@echo "$(YELLOW)Generating coverage report...$(RESET)"
	@lcov --capture --directory . --output-file coverage.info
	@rm -rf out
	@mkdir -p out
	@genhtml coverage.info --output-directory out
	@echo "$(GREEN)HTML report generated in out/index.html$(RESET)"

clean:
	@echo "$(RED)Cleaning up...$(RESET)"
	@rm -rf *.a $(OBJ) *.o test *.gc* */*.gc* coverage.info out
	@echo "$(GREEN)Cleanup complete$(RESET)"

html:
	@open out/index.html

style:
	cp ../materials/linters/.clang-format .
	clang-format -i *.c *.h tests/*.c tests/*.h
	rm .clang-format