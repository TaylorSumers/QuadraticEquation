CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic -Iinclude
LDLIBS := -lm

APP := quadratic_equation.exe

SOLVER_TEST := test_equation_solving.exe
INPUT_TEST := test_check_input.exe
TEST_APPS := $(SOLVER_TEST) $(INPUT_TEST)

APP_SOURCES := \
	src/main.c \
	src/cmp.c \
	src/io.c \
	src/equation_solving.c

HEADERS := \
	include/equation_solving.h \
	include/io.h \
	include/cmp.h

.PHONY: all run test docs clean

all: $(APP)

$(APP): $(APP_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $@ $(LDLIBS)

$(SOLVER_TEST): tests/test_equation_solving.c src/equation_solving.c src/cmp.c $(HEADERS)
	$(CC) $(CFLAGS) \
		tests/test_equation_solving.c \
		src/equation_solving.c \
		src/cmp.c \
		-o $@ $(LDLIBS)

$(INPUT_TEST): tests/test_check_input.c src/io.c $(HEADERS)
	$(CC) $(CFLAGS) \
		tests/test_check_input.c \
		src/io.c \
		-o $@ $(LDLIBS)

run: $(APP)
	./$(APP)

test: $(TEST_APPS) tests/random_test_cases.csv
	./$(SOLVER_TEST)
	./$(INPUT_TEST)

docs:
	doxygen Doxyfile

clean:
	$(RM) $(APP) $(TEST_APPS)