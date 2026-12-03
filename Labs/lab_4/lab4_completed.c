#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>

#define COLUMNS 3

void exchange(void *i, void *j, size_t size)
{
    unsigned char *first = i;
    unsigned char *second = j;
    for (size_t k = 0; k < size; ++k) {
        unsigned char temporary = first[k];
        first[k] = second[k];
        second[k] = temporary;
    }
}

int matrixMin(size_t rows, int (*matrix)[COLUMNS])
{
    assert(rows > 0 && matrix != NULL);
    int minimum = matrix[0][0];
    for (size_t i = 0; i < rows; ++i)
        for (size_t j = 0; j < COLUMNS; ++j)
            if (matrix[i][j] < minimum) minimum = matrix[i][j];
    return minimum;
}

int myStrCmp(const char *first, const char *second)
{
    while (*first != '\0' && *first == *second) {
        ++first;
        ++second;
    }
    unsigned char a = (unsigned char)*first;
    unsigned char b = (unsigned char)*second;
    return (a > b) - (a < b);
}

int addUnique(int **array, size_t *size, int value)
{
    for (size_t i = 0; i < *size; ++i)
        if ((*array)[i] == value) return 0;
    if (*size >= SIZE_MAX / sizeof **array) return -1;
    int *temporary = realloc(*array, (*size + 1) * sizeof **array);
    if (temporary == NULL) return -1;
    *array = temporary;
    (*array)[*size] = value;
    ++*size;
    return 1;
}

void printArray(const int *array, size_t size)
{
    for (size_t i = 0; i < size; ++i)
        printf("%s%d", i == 0 ? "" : " ", array[i]);
    putchar('\n');
}

unsigned long long naturalSum(unsigned int n)
{
    if (n == 0) return 0;
    return n + naturalSum(n - 1);
}

unsigned long long fibonacci(unsigned int n)
{
    if (n < 2) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int *myMin(int *array, size_t size)
{
    if (array == NULL || size == 0) return NULL;
    int *minimum = array;
    for (size_t i = 1; i < size; ++i)
        if (array[i] < *minimum) minimum = &array[i];
    return minimum;
}

int main()
{
    // Задание 1 (творческое). exchange
    // Напишите функцию exchange(void *i, void *j, size_t size), которая меняет значения двух ячеек местами.
    // Местами должны поменяться `size` байт.
    // Напишите как можно больше тестов для этой функции (не меньше 5)
    // При желании: используйте фреймворк наподобие MinUnit https://github.com/siu/minunit

    {
        int a = 1, b = -7;
        exchange(&a, &b, sizeof a);
        assert(a == -7 && b == 1);

        char c = 'A', d = 'Z';
        exchange(&c, &d, sizeof c);
        assert(c == 'Z' && d == 'A');

        double x = 1.5, y = -2.25;
        exchange(&x, &y, sizeof x);
        assert(x == -2.25 && y == 1.5);

        int first[3] = {1, 2, 3}, second[3] = {4, 5, 6};
        exchange(first, second, sizeof first);
        assert(first[0] == 4 && first[1] == 5 && first[2] == 6);
        assert(second[0] == 1 && second[1] == 2 && second[2] == 3);

        struct Item { int number; double value; } p = {1, 2.5}, q = {7, 8.5};
        exchange(&p, &q, sizeof p);
        assert(p.number == 7 && p.value == 8.5 && q.number == 1 && q.value == 2.5);

        exchange(&a, &a, sizeof a);
        assert(a == -7);

        exchange(&a, &b, 0);
        assert(a == -7 && b == 1);
        puts("1: 7 exchange tests passed");
    }

    // Задание 2. Указатели на массивы в качестве аргументов.
    // Напишите функцию поиска минимального элемента в динамическом двухмерном массиве целых чисел

    {
        size_t rows = 2;
        int (*matrix)[COLUMNS] = malloc(rows * sizeof *matrix);
        if (matrix == NULL) return 1;
        int values[2][COLUMNS] = {{8, -3, 5}, {2, -9, 4}};
        for (size_t i = 0; i < rows; ++i)
            for (size_t j = 0; j < COLUMNS; ++j) matrix[i][j] = values[i][j];
        int minimum = matrixMin(rows, matrix);
        assert(minimum == -9);
        printf("2: minimum = %d\n", minimum);
        free(matrix);
    }

    // Задание 3. Напишите функцию сравнения двух строк - `myStrCmp`:
    // Функция должна принимать два указателя на сравниваемые
    // строки (возможно, понадобится сказать компилятору, что функция
    // не имеет права модифицировать содержимое строк)
    // Функция должна возвращать отрицательное значение, если
    // первая строка лексиграфически меньше второй, 0 - если они равны
    // и положительное значение, если первая строка больше второй.
    // Вспомните, что признаком конца строки является нулевой байт.
    // Пользоваться функцией `strcmp` из библиотеки нельзя

    {
        assert(myStrCmp("abc", "abc") == 0);
        assert(myStrCmp("abc", "abd") < 0);
        assert(myStrCmp("abd", "abc") > 0);
        assert(myStrCmp("", "a") < 0);
        assert(myStrCmp("ab", "abc") < 0);
        assert(myStrCmp("abc", "ab") > 0);
        assert(myStrCmp("", "") == 0);
        const char high[] = {(char)0xff, '\0'};
        assert(myStrCmp(high, "a") > 0);
        printf("3: myStrCmp(abc, abd) = %d\n", myStrCmp("abc", "abd"));
    }

    // Задание 4. Создайте одномерный динамический массив, заполните его значениями.
    // Напишите функцию, которая добавляет в массив новое значение только при условии,
    // что такого значения в массиве еще нет. Подсказка: при этом размер
    // массива должен увеличиться!
    // Для проверки напишите функцию, которая выводит значения всех элементов на экран

    {
        size_t size = 3;
        int *array = malloc(size * sizeof *array);
        if (array == NULL) return 1;
        array[0] = 4;
        array[1] = 1;
        array[2] = 7;
        printf("4: before: ");
        printArray(array, size);
        int status = addUnique(&array, &size, 1);
        if (status < 0) { free(array); return 1; }
        assert(status == 0 && size == 3);
        printf("After duplicate: ");
        printArray(array, size);
        status = addUnique(&array, &size, 9);
        if (status < 0) { free(array); return 1; }
        assert(status == 1 && size == 4 && array[3] == 9);
        printf("After new value: ");
        printArray(array, size);
        free(array);
    }

    // Задание 5. Рекурсивные функции.
    // 5a. Напишите рекурсивную функцию вычисления суммы первых N натуральных чисел
    // 5б. Напишите рекурсивную функцию для вычисления N-го числа Фибоначчи

    {
        unsigned int n = 10;
        unsigned long long sum = naturalSum(n);
        unsigned long long number = fibonacci(n);
        assert(naturalSum(0) == 0 && naturalSum(1) == 1 && sum == 55);
        assert(fibonacci(0) == 0 && fibonacci(1) == 1 && number == 55);
        printf("5a: sum(10) = %llu\n", sum);
        printf("5b: F(10) = %llu\n", number);
    }

    // Задание 6. Возвращение адреса.
    // Напишите функцию, которая находит минимальное значение в массиве,
    // таким образом, чтобы ее вызов можно было использовать слева от знака
    // равенства: *myMin(параметры) = 0;
    // подсказка: функция должна возвращать указатель

    {
        int array[] = {4, -7, 2, -7, 9};
        size_t size = sizeof array / sizeof *array;
        assert(myMin(array, size) == &array[1]);
        *myMin(array, size) = 0;
        assert(array[1] == 0 && array[3] == -7);
        printf("6: ");
        printArray(array, size);
        assert(myMin(NULL, 0) == NULL);
    }

    return 0;
}
