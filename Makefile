CC := gcc
CFLAGS := -std=c11 -Wall -Wextra -Wpedantic
LDLIBS := -lm

APP := quadratic_equation.exe
TEST_APP := test_equation_solving.exe

APP_SOURCES := \
	src/main.c \
	src/io.c \
	src/equation_solving.c

TEST_SOURCES := \
	tests/test_equation_solving.c \
	src/equation_solving.c

HEADERS := \
	include/equation_solving.h \
	include/io.h \
	include/constants.h \
	include/cmp.h

.PHONY: all run test docs clean

all: $(APP)

$(APP): $(APP_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(APP_SOURCES) -o $@ $(LDLIBS)

$(TEST_APP): $(TEST_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(TEST_SOURCES) -o $@ $(LDLIBS)

run: $(APP)
	./$(APP)

test: $(TEST_APP) tests/random_test_cases.csv
	./$(TEST_APP)

docs:
	doxygen Doxyfile

clean:
	$(RM) $(APP) $(TEST_APP)