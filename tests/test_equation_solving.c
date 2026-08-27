#include <stdbool.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include "equation_solving.h"

#define RED     "\x1b[31m"
#define GREEN   "\x1b[32m"
#define RESET   "\x1b[0m"

#define NTESTSRANDOM 100    // Количество случайно сгенерированных тестов
#define TEST_NAME_SIZE 32   // Максимальный размер имени теста

#define TESTS_FILE_PATH "tests/random_test_cases.csv"
#define FAILED_TEST_OUTPUT_FSTR "a = %lg b = %lg c = %lg\nEXPECTED:\tnRoots = %d\tx1 = %lg\tx2 = %lg\nACTUAL:  \tnRoots = %d\tx1 = %lg\tx2 = %lg\n"

typedef struct TestCase {
    char name[TEST_NAME_SIZE];
    double a;
    double b;
    double c;

    int expectedNRoots;
    double expectedX1;
    double expectedX2;
} TestCase;

typedef struct TestResult{
    bool passed;
    int nRoots;
    double X1;
    double X2;
} TestResult;

const TestCase testsBoundary[] = {
    {"two roots",               1, -3, 2,     2,              1,  2   },
    {"double root",             1,  2, 1,     1,              -1, 0   },
    {"no roots",                1,  2, 3,     0,              0,  0   },
    {"linear",                  0,  2, 4,     1,              -2, 0   },
    {"contradiction",           0,  0, 5,     0,              0,  0   },
    {"identity",                0,  0, 0,     INF_ROOTS,      0,  0   },
    {"zero root",               1,  0, 0,     1,              0,  0   },
    {"symmetric roots",         1,  0, -4,    2,              -2, 2   },
    {"negative a",              -1, 3, -2,    2,              1,  2   },
    {"linear zero",             0, -5,  0,    1,              0,  0   },
    {"negative contradiction",  0,  0, -7,    0,              0,  0   },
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

static bool FillRandomTests(void) {
    FILE* file = fopen(TESTS_FILE_PATH, "r");

    if (file == NULL) {
        printf(RED "Cannot open test file" RESET);
        return false;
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
    return true;
}

static bool NearlyEqual(double actual, double expected) {
    const double eps = 1e-6;
    return fabs(actual - expected) <= eps;
}

static int GetBoundaryTestsAmount(void) {
    return sizeof(testsBoundary) / sizeof(testsBoundary[0]);
}

static TestResult RunTest(TestCase test){
    TestResult result ={
        .X1 = NAN,
        .X2 = NAN
    };

    result.nRoots = SolveEquation(test.a, test.b, test.c, &result.X1, &result.X2);
    result.passed = result.nRoots == test.expectedNRoots; 


    if (result.passed && result.nRoots == 1) {
        result.passed = NearlyEqual(result.X1, test.expectedX1);
    }

    if (result.passed && result.nRoots == 2) {
        bool direct =
            NearlyEqual(result.X1, test.expectedX1) &&
            NearlyEqual(result.X2, test.expectedX2);

        bool reversed =
            NearlyEqual(result.X1, test.expectedX2) &&
            NearlyEqual(result.X2, test.expectedX1);

        result.passed = direct || reversed;
    }
    return result;
}

static void PrintFailedTest(TestCase test, TestResult result){
    printf(FAILED_TEST_OUTPUT_FSTR, 
        test.a, test.b, test.c, test.expectedNRoots, test.expectedX1, test.expectedX2,
        result.nRoots, result.X1, result.X2
    );
}

static void PrintTestResult(TestCase test, TestResult result){
    printf("[%s] %s\n", result.passed ? GREEN "PASS" RESET : RED "FAIL" RESET, test.name);
    if(!result.passed){
        PrintFailedTest(test, result);
    }
}

int main(void)
{
    bool randomTestsFilled = FillRandomTests();
    int failed = 0;
    int nBoudaryTests = GetBoundaryTestsAmount();
    TestResult result;

    for (int i = 0; i < nBoudaryTests; i++) {
        result = RunTest(testsBoundary[i]); 
        if (!result.passed) {
            ++failed;
        }
        PrintTestResult(testsBoundary[i], result);
    }

    if (randomTestsFilled){
        for (int i = 0; i < NTESTSRANDOM; i++){
            result = RunTest(testsRandom[i]);
            if (!result.passed) {
                ++failed;
            }
            PrintTestResult(testsRandom[i], result);
        }
    }


    printf("%d tests, %d failed\n", nBoudaryTests + (randomTestsFilled ? NTESTSRANDOM : 0), failed);
    return failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}