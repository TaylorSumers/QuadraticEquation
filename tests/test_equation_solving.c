#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "../include/equation_solving.h"
#include "../include/constants.h"

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define RESET   "\x1b[0m"

#define NTESTSRANDOM 100
#define TEST_NAME_SIZE 32

typedef struct {
    char name[TEST_NAME_SIZE];
    double a;
    double b;
    double c;

    int expectedNRoots;
    double expectedX1;
    double expectedX2;
} TestCase;

const TestCase testsBoundary[] = {
    {"two roots",     1, -3, 2,     2,              1,  2   },
    {"double root",   1,  2, 1,     1,              -1, 0   },
    {"no roots",      1,  2, 3,     0,              0,  0   },
    {"linear",        0,  2, 4,     1,              -2, 0   },
    {"contradiction", 0,  0, 5,     0,              0,  0   },
    {"identity",      0,  0, 0,     SS_INF_ROOTS,   0,  0   },
    {"zero root",     1,  0, 0,     1,              0,  0   },
    {"symmetric rts", 1,  0, -4,    2,              -2, 2   },
    {"negative a",    -1, 3, -2,    2,              1,  2   },
    {"linear zero",   0, -5,  0,    1,              0,  0   },
    {"negative contr",0,  0, -7,    0,              0,  0   },
    {"small positive D",
        1, 0, -5e-7,
        2, -0.0007071067811865475, 0.0007071067811865475},
    {"small negative D",
        1, 0, 5e-7,
        0, 0, 0},
    {"roots close together",
        1, 2, 0.99999,
        2, -1.0031622776601684, -0.9968377223398316},
    /* D = 5e-7: положительный, но считается нулём */
    {"positive D inside EPS",
        1, 0, -1.25e-7,
        1, 0, 0},
    /* D = -5e-7: отрицательный, но считается нулём */
    {"negative D inside EPS",
        1, 0, 1.25e-7,
        1, 0, 0},
    /* D примерно равен EPS: проверяет строгие < и > */
    {"D exactly at EPS",
        1, 0, -2.5e-7,
        1, 0, 0},
    /* Большой масштаб, но дискриминант ещё помещается в double */
    {"large coefficients",
        1e150, -3e150, 2e150,
        2, 1, 2},
};

TestCase testsRandom[NTESTSRANDOM];

static void FillRandomTests(){
    FILE* file = fopen("tests/random_test_cases.csv", "r");

    if (file == NULL) {
        printf(RED "Cannot open test file" RESET);
        return;
    }

    TestCase test;



    for (int i = 0; i < NTESTSRANDOM; i++){
        snprintf(
            test.name,
            TEST_NAME_SIZE,
            "RandomTest%d",
            i + 1
        );

        fscanf(
            file,
            "%lg,%lg,%lg,%d,%lg,%lg",
            &test.a,
            &test.b,
            &test.c,
            &test.expectedNRoots,
            &test.expectedX1,
            &test.expectedX2
        );
        testsRandom[i] = test;
    }
}

static bool NearlyEqual(double actual, double expected)
{
    const double tolerance = 1e-6;
    return fabs(actual - expected) <= tolerance;
}

static int GetTestsCount(){
    return sizeof(testsBoundary) / sizeof(testsBoundary[0]);
}

static bool RunTest(TestCase test){
    double x1 = NAN;
    double x2 = NAN;

    int nRoots = SolveEquation(
        test.a,
        test.b,
        test.c,
        &x1,
        &x2
    );

    bool passed = nRoots == test.expectedNRoots;

    if (passed && nRoots == 1) {
        passed = NearlyEqual(x1, test.expectedX1);
    }

    if (passed && nRoots == 2) {
        bool direct =
            NearlyEqual(x1, test.expectedX1) &&
            NearlyEqual(x2, test.expectedX2);

        bool reversed =
            NearlyEqual(x1, test.expectedX2) &&
            NearlyEqual(x2, test.expectedX1);

        passed = direct || reversed;
    }
    return passed;
}

static void PrintTestResult(bool passed, const char* name){
    printf("[%s] %s\n", passed ? GREEN "PASS" RESET : RED "FAIL" RESET, name);
}

int main()
{
    FillRandomTests();
    int failed = 0;
    int nTests = GetTestsCount();
    bool passed = false;

    for (int i = 0; i < nTests; i++) {
        passed = RunTest(testsBoundary[i]); 
        if (!passed) {
            ++failed;
        }
        PrintTestResult(passed, testsBoundary[i].name);
    }

    for (int i = 0; i < NTESTSRANDOM; i++){
        passed = RunTest(testsRandom[i]);
        if (!passed) {
            ++failed;
        }
        PrintTestResult(passed, testsRandom[i].name);
    }

    printf("%d tests, %d failed\n", nTests + NTESTSRANDOM, failed);
    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}