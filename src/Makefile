CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

SRC_DIRS = ./s21_string ./s21_sprintf ./s21_sscanf ./s21_bonus
ALL_STRING = $(foreach dir, $(SRC_DIRS), $(wildcard $(dir)/*.c))
S21TEST = $(wildcard ./s21_tests/*.c)

OS = $(shell uname)
ifeq ($(OS), Darwin)
OS_FLAGS = -lcheck -lm -L /opt/homebrew/Cellar/check/0.15.2/lib
GCOV_FLAGS = -fprofile-arcs -ftest-coverage
else
OS_FLAGS = -lcheck -lsubunit -lpthread -lrt -lm
GCOV_FLAGS = -lgcov -fprofile-arcs -ftest-coverage
endif

all: s21_string.a

s21_string.a:
	@$(CC) $(CFLAGS) $(ALL_STRING) -c
	ar rc s21_string.a *.o
	ranlib s21_string.a

s21_string_gcov.a:
	@$(CC) $(CFLAGS) $(GCOV_FLAGS) $(ALL_STRING) -c
	ar rc s21_string_gcov.a *.o
	ranlib s21_string_gcov.a

test: s21_test.o s21_string.a s21_string_gcov.a
	@$(CC) $(CFLAGS) -o s21_test s21_test.o s21_string_gcov.a $(GCOV_FLAGS) $(OS_FLAGS)
	./s21_test

s21_test.o:
	@$(CC) $(CFLAGS) -c $(S21TEST) -o s21_test.o

gcov_report:
	lcov -t "s21_test" -o test.info --no-external -c -d .
	genhtml -o report test.info
	open report/index.html
	rm -rf *.gcno *gcda *.gco

style:
	clang-format -n -style=google s21_string.h $(ALL_STRING) $(S21TEST)
	cppcheck --enable=all --suppress=missingIncludeSystem ./

leaks: s21_test.o s21_string.a
	@$(CC) $(CFLAGS) -o s21_test s21_test.o s21_string.a $(OS_FLAGS)
	valgrind --tool=memcheck --leak-check=yes ./s21_test

clean:
	rm -rf s21_string.a *.o *.a *.txt
	rm -rf s21_test
	rm -rf *.gcno *gcda *.gco
	rm -rf report test.info

rebuild: clean all