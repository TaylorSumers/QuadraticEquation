# Quadratic Equation Solver

A C-language tutorial project for solving equations of the form::

\[
ax^2 + bx + c = 0
\]

## Требования

To build, you need:

- GCC compiler with C11 support;
- GNU Make;
- Doxygen — for documentation generation only.

On Windows, you can use MinGW-w64 and `mingw32-make`.

## Сборка

### Windows

```powershell
mingw32-make
```

### Linux и macOS

```sh
make
```

After building, the file `quadratic_equation.exe` will be created.

## Запуск

```powershell
mingw32-make run
```

Либо непосредственно:

```powershell
.\quadratic_equation.exe
```

The program expects three coefficients, separated by spaces:

```text
1 -3 2
```

Example of result:

```text
x1 = 1, x2 = 2
```

The input must contain exactly three finite numbers. Additional values ​​and extraneous characters are considered errors.

## Запуск тестов

```powershell
mingw32-make test
```

The project includes:

- Boundary tests of the equation solution function;
- 100 tests downloaded from `tests/random_test_cases.csv`;
- Coefficient validity tests.

The testing process returns a non-zero exit code if at least one test fails.

## Генерация документации

```powershell
mingw32-make docs
```

HTML documentation will be created in the directory:

```text
docs/html/
```

Main page of documentation:

```text
docs/html/index.html
```

## Очистка результатов сборки

```powershell
mingw32-make clean
```

The command removes the main program and test executables.

## Сравнение вещественных чисел

To compare values ​​of type `double`, the permissible absolute error is used:

```c
#define EPS 1e-6
```

Values ​​that differ by no more than 'EPS' are considered equal. A coefficient whose absolute value does not exceed 'EPS' is considered zero.




