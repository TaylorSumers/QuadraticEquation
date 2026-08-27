#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <float.h>

#include "io.h"

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define RESET   "\x1b[0m"

#define TEST_NAME_SIZE 32 // Максимальный размер имени теста
#define FAILED_TEST_OUTPUT_FSTR "a = %lg b = %lg c = %lg\nEXPECTED: %s\nACTUAL:   %s\n"

typedef struct TestCase {
    char name[TEST_NAME_SIZE];

    int inputCount;
    double a;
    double b;
    double c;

    bool expected;
} TestCase;

const TestCase tests[] = {
        {"three finite numbers",
         3, 1.0, 2.0, 3.0, true},

        {"three zeros",
         3, 0.0, 0.0, 0.0, true},

        {"negative numbers",
         3, -1.0, -2.0, -3.0, true},

        {"maximum finite values",
         3, DBL_MAX, -DBL_MAX, 0.0, true},

        {"only two values",
         2, 1.0, 2.0, 0.0, false},

        {"only one value",
         1, 1.0, 0.0, 0.0, false},

        {"no values",
         0, 0.0, 0.0, 0.0, false},

        {"end of file",
         EOF, 0.0, 0.0, 0.0, false},

        {"too many values",
         4, 1.0, 2.0, 3.0, false},

        {"NaN in a",
         3, NAN, 2.0, 3.0, false},

        {"NaN in b",
         3, 1.0, NAN, 3.0, false},

        {"positive infinity",
         3, 1.0, INFINITY, 3.0, false},

        {"negative infinity",
         3, 1.0, 2.0, -INFINITY, false}
};

static const char* BoolToString(bool val){
    return val ? "TRUE" : "FALSE"; 
}

static int GetTestsCount(void){
    return sizeof(tests) / sizeof(tests[0]);
}

static bool RunTest(TestCase test, bool* actual){
    *actual = CheckInput(
        test.inputCount,
        test.a,
        test.b,
        test.c
    );

    return *actual == test.expected;
}

static void PrintFailedTest(TestCase test, bool actual){
    printf(FAILED_TEST_OUTPUT_FSTR, 
        test.a, test.b, test.c, BoolToString(test.expected), BoolToString(actual)
    );
}

static void PrintTestResult(bool passed, TestCase test, bool actual){
    printf("[%s] %s\n", passed ? GREEN "PASS" RESET : RED "FAIL" RESET, test.name);
    if(!passed){
        PrintFailedTest(test, actual);
    }
}

int main(void){
    int failed = 0;
    bool passed = false;
    int nTests = GetTestsCount();
    bool actual = false;

    for (int i = 0; i < nTests; i++) {
        passed = RunTest(tests[i], &actual); 
        if (!passed) {
            ++failed;
        }
        PrintTestResult(passed, tests[i], actual);
    }

    printf("%d tests, %d failed\n", nTests, failed);
    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}