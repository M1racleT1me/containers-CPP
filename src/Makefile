CC=g++
CXX=-Wall -Wextra -Werror -std=c++17 -pedantic -g
GCOV_FLAGS=--coverage -fprofile-arcs -ftest-coverage
LCOV_FLAGS=--no-external -c -d . --rc lcov_branch_coverage=1
REPORTDIR = gcov_report
SRC_DIR := ./

ifeq ($(shell uname), Linux)
TESTFLAGS=-lgtest -lgtest_main -pthread -lstdc++ -lrt
IGNORE = --ignore-errors source
OPEN=xdg-open
else
TESTFLAGS=-lgtest -lgtest_main -lpthread
IGNORE = --ignore-errors category,source,gcov,inconsistent
OPEN=open
endif

all: clean test gcov_report

test:
	$(CC) $(CXX) $(GCOV_FLAGS) tests/*.cpp $(TESTFLAGS) -o s21_tests && ./s21_tests

clang_n:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -n tests/*.cpp *.h containers/*/*
	rm .clang-format

clang_i:
	cp ../materials/linters/.clang-format ../src/.clang-format
	clang-format -i tests/*.cpp *.h containers/*/*
	rm .clang-format

gcov_report: test
	lcov -t "s21_containers test" -o s21_containers.info $(LCOV_FLAGS) $(IGNORE)
	genhtml --output-directory $(REPORTDIR) $(IGNORE) s21_containers.info
	$(OPEN) ./$(REPORTDIR)/index.html

cpp:
	@cppcheck --enable=all --suppress=missingIncludeSystem --check-config --language=c++ containers/*/* tests/* *.h

mem: test
ifeq ($(shell uname -s),Linux)
	@valgrind  --leak-check=full --track-origins=yes ./s21_tests
else
	@CK_FORK=no leaks --atExit -- ./s21_tests 
endif

clean:
	rm -rf s21_tests ./*.o ./*.a ./a.out ./*.gcno ./*.gcda ./$(REPORTDIR) *.info ./*.info report */*.gch */obj *.dSYM

.PHONY: clean test gcov_report clang_n clang_i cpp mem