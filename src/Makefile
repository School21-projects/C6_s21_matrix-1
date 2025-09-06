CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11 -pedantic -lm
GCOV_FLAGS = --coverage -lgcov -fprofile-arcs -ftest-coverage
CHECK_LIBS = -lcheck -lsubunit -lpthread -lrt -lm

SUITE_CASES_C = tests/s21_*.c
SUITE_CASES_O = s21_*.o

FLAG_C = -c
FLAG_O = -o

all: s21_matrix.a

s21_matrix.a: s21_matrix.o
	@ar rcs s21_matrix.a s21_matrix.o

s21_matrix.o: s21_matrix.c s21_matrix.h
	@$(CC) $(CFLAGS) -c s21_matrix.c

test: clean
	$(CC) $(FLAGS) -o test --coverage s21_matrix.c $(SUITE_CASES_C) $(CHECK_LIBS)
	./test
	rm -rf *.gcno *gcda *.gco *.o *.a

gcov_report: clean
	$(CC) $(FLAGS) -o test --coverage s21_matrix.c $(SUITE_CASES_C) $(CHECK_LIBS)
	./test
	lcov -t "test" -o test.info --no-external -c -d .
	genhtml -o report test.info
	open report/index.html
	rm -rf *.gcno *gcda *.gco *.o *.a

style:
	cppcheck --enable=all --suppress=missingIncludeSystem ./
	clang-format -n -style=google *.c *.h ./tests/*.c

clean:
	rm -rf s21_matrix.a *.o *.a
	rm -rf test
	rm -rf *.gcno *gcda *.gco
	rm -rf report test.info

valgrind:
	$(CC) $(FLAGS) -o test --coverage s21_matrix.c $(SUITE_CASES_C) $(CHECK_LIBS)
	valgrind --tool=memcheck --leak-check=yes ./test

rebuild: clean all
