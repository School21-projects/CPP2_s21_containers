TARGET = s21_containers.a
CC = g++
CFLAGS = -Wall -Werror -Wextra -std=c++20
TEST_FLAGS = -lgtest -lgtest_main -pthread
TEST_TARGET = test_elf

all: test

clean:
	@rm -rf *.o *.a *.out *.log $(TEST_TARGET)

test: clean
	@$(CC) $(CFLAGS) tests/*.cc tests/*.cpp $(TEST_FLAGS) -o $(TEST_TARGET)
	./$(TEST_TARGET)

valgrind: clean
	@$(CC) $(CFLAGS) tests/*.cc tests/*.cpp $(TEST_FLAGS) -o $(TEST_TARGET)
	@CK_FORK=no valgrind --tool=memcheck --leak-check=yes  \
	--log-file="valgrind.log" -v --verbose -q --quiet -s ./$(TEST_TARGET)

check_style:
	@find . \( -name '*.h' -o -name '*.cc' -name '*.cpp' \) -print0 | xargs -0 clang-format -n

format_style:
	@find . \( -name '*.h' -o -name '*.cc' -name '*.cpp' \) -print0 | xargs -0 clang-format -i
