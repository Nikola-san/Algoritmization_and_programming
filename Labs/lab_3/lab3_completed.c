#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <limits.h>
#include <errno.h>
#include <ctype.h>
#include <time.h>


static int read_int(int *result)
{
    char token[64], *end;
    size_t length = 0;
    int ch, too_long = 0;
    do { ch = getchar(); } while (ch != EOF && isspace((unsigned char)ch));
    if (ch == EOF) return 0;
    do {
        if (length + 1 < sizeof token) token[length++] = (char)ch;
        else too_long = 1;
        ch = getchar();
    } while (ch != EOF && !isspace((unsigned char)ch));
    /* Оставляем разделитель: перед чтением строк дочитаем текущую строку. */
    if (ch != EOF) ungetc(ch, stdin);
    token[length] = '\0';
    if (too_long) return 0;
    errno = 0;
    long value = strtol(token, &end, 10);
    if (errno || end == token || *end || value < INT_MIN || value > INT_MAX) return 0;
    *result = (int)value;
    return 1;
}

int main()
{
    // Задание 1. Объявите трехмерный статический N*M*K массив и сформируйте указанные
    // значения элементов следующим образом:
    // а) проинициализируйте массив при объявлении
    // б) объявите неинициализированный массив и присвойте значения элементам
    //	с помощью кода (используйте один или несколько циклов)
    //					 |--------|
    //				   / |3  3  3 |
    //     			 |---------|3 |
    //			   / | 2  2  2 |3 |
    //			  |---------|2 |__|
    //			  | 1  1  1 |2 | /
    //			  | 1  1  1 |__|
    //			  | 1  1  1 | /
    //			  |_________|
    //
    // в) найдите сумму элементов массива

    {
        enum { N = 3, M = 3, K = 3 };
        /* 1а: первый индекс задаёт слой; каждый слой имеет своё значение. */
        int initialized[N][M][K] = {
            {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}},
            {{2, 2, 2}, {2, 2, 2}, {2, 2, 2}},
            {{3, 3, 3}, {3, 3, 3}, {3, 3, 3}}
        };
        /* 1б: встроенный массив фиксированного размера, без инициализатора. */
        int assigned[N][M][K];
        long long sum_initialized = 0, sum_assigned = 0;
        for (int i = 0; i < N; ++i) {
            for (int j = 0; j < M; ++j) {
                for (int k = 0; k < K; ++k) {
                    assigned[i][j][k] = i + 1;
                    sum_initialized += initialized[i][j][k];
                    sum_assigned += assigned[i][j][k];
                }
            }
        }
        printf("1: sums = %lld, %lld (expected 54)\n", sum_initialized, sum_assigned);
    }

    // Задание 2.1 Создайте динамический двухмерный массив с размерностями,
    // вычисляемыми в процессе выполнения программы - N*M.
    // Задайте значения элементов помощью генератора [псевдо]случайных чисел.
    // Найдите  сумму элементов.
    // Подсказка: для генерации [псевдо]случайных чисел используйте функцию
    // стандартной библиотеки rand() (<stdlib.h>)

    int N, M;
    printf("2.1: enter N and M (positive integers): ");
    if (!read_int(&N) || !read_int(&M) || N <= 0 || M <= 0) {
        fprintf(stderr, "Invalid dimensions\n");
        return 1;
    }
    /* Проверки до умножений и выделения памяти. Значения матрицы: 0..99. */
    if ((size_t)N > SIZE_MAX / sizeof(int *) ||
        (size_t)M > SIZE_MAX / sizeof(int) ||
        (size_t)N > SIZE_MAX / sizeof(double) ||
        (uintmax_t)N > (uintmax_t)LLONG_MAX / 99u / (uintmax_t)M) {
        fprintf(stderr, "Dimensions are too large\n");
        return 1;
    }
    int **matrix = malloc((size_t)N * sizeof *matrix);
    if (matrix == NULL) { fprintf(stderr, "Allocation failed\n"); return 1; }
    for (int i = 0; i < N; ++i) {
        matrix[i] = malloc((size_t)M * sizeof *matrix[i]);
        if (matrix[i] == NULL) {
            for (int row = 0; row < i; ++row) free(matrix[row]);
            free(matrix);
            fprintf(stderr, "Allocation failed\n");
            return 1;
        }
    }
    srand((unsigned int)time(NULL));
    long long total = 0;
    puts("2.1: original matrix:");
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            matrix[i][j] = rand() % 100;
            total += matrix[i][j];
            printf("%d ", matrix[i][j]);
        }
        putchar('\n');
    }
    printf("Sum = %lld\n", total);

    // Задание 2.2 В сформированном массиве отсортируйте каждую строку по
    // убыванию значений. Используйте сортировку "выбором"

    /* Выбор максимума из оставшейся части строки и обмен с текущим элементом. */
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M - 1; ++j) {
            int maximum = j;
            for (int k = j + 1; k < M; ++k)
                if (matrix[i][k] > matrix[i][maximum]) maximum = k;
            int temporary = matrix[i][j];
            matrix[i][j] = matrix[i][maximum];
            matrix[i][maximum] = temporary;
        }
    }
    puts("2.2: rows sorted descending:");
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) printf("%d ", matrix[i][j]);
        putchar('\n');
    }

    // Задание 2.3 Объявите одномерный массив размерностью N.
    // Присвойте i-му элементу одномерного массива
    // среднее значение элементов i-ой строки двухмерного массива

    /* Размер N известен во время выполнения: одномерный массив тоже динамический. */
    double *averages = malloc((size_t)N * sizeof *averages);
    if (averages == NULL) {
        for (int i = 0; i < N; ++i) free(matrix[i]);
        free(matrix);
        fprintf(stderr, "Allocation failed\n");
        return 1;
    }
    puts("2.3: row averages:");
    for (int i = 0; i < N; ++i) {
        long long row_sum = 0;
        for (int j = 0; j < M; ++j) row_sum += matrix[i][j];
        averages[i] = (double)row_sum / M;
        printf("row %d: %.6f\n", i, averages[i]);
    }
    free(averages);
    for (int i = 0; i < N; ++i) free(matrix[i]);
    free(matrix);

    // Задание 3.1 Напишите фрагмент кода, который вводит N целых чисел с
    // клавиатуры в объявленный Вами встроенный одномерный массив, каждый раз
    // упорядочивая полученный на предыдущем шаге массив по возрастанию и выводя на экран

    {
        enum { CAPACITY = 100 };
        int values[CAPACITY], count;
        printf("3.1: enter count (0..100), then integers: ");
        if (!read_int(&count) || count < 0 || count > CAPACITY) return 1;
        for (int length = 0; length < count; ++length) {
            int value;
            if (!read_int(&value)) return 1;
            int position = length;
            /* Вставка в уже отсортированный префикс; повторы допускаются. */
            while (position > 0 && values[position - 1] > value) {
                values[position] = values[position - 1];
                --position;
            }
            values[position] = value;
            printf("3.1 step %d:", length + 1);
            for (int i = 0; i <= length; ++i) printf(" %d", values[i]);
            putchar('\n');
        }
    }

    // Задание 3.2 Простой поиск.
    // Модифицируйте предыдущее задание следующим образом: очередное значение
    // вводится в массив только при условии, что там еще такого нет (т.е. дубли игнорируются)
    // необходимо применить алгоритм бинарного поиска.
    // какова временная сложность этого алгоритма в О-нотации?

    {
        enum { CAPACITY = 100 };
        int values[CAPACITY], count, length = 0;
        printf("3.2: enter attempt count (0..100), then integers: ");
        if (!read_int(&count) || count < 0 || count > CAPACITY) return 1;
        for (int attempt = 0; attempt < count; ++attempt) {
            int value;
            if (!read_int(&value)) return 1;
            /* Бинарный поиск первой позиции, где элемент >= value: [left,right). */
            int left = 0, right = length;
            while (left < right) {
                int middle = left + (right - left) / 2;
                if (values[middle] < value) left = middle + 1;
                else right = middle;
            }
            int duplicate = left < length && values[left] == value;
            if (!duplicate) {
                for (int i = length; i > left; --i) values[i] = values[i - 1];
                values[left] = value;
                ++length;
            }
            printf("3.2 step %d%s:", attempt + 1, duplicate ? " (duplicate ignored)" : "");
            for (int i = 0; i < length; ++i) printf(" %d", values[i]);
            putchar('\n');
        }
        /* Поиск O(log L), вставка O(L); всего O(count^2) в худшем случае.
           Вывод всего массива после каждого ввода также требует O(L). */
    }

    // Задание 4. Напишите программу, которая
    // вводит строки с клавиатуры в двумерный встроенный массив 5*80 элементов типа char;
    // признаком конца ввода является символ * (то есть строка - "*") или
    // заполнение массива (ввели 5 строк, больше свободных строк нет);
    // затем производится сортировка строк в алфавитном порядке.
    // Пояснение: не следует для сортировки сложных объектов физически
    // перемещать их в памяти. Намного эффективнее завести массив
    // указателей на соответствующие строки и перемещать только указатели.

    // Подсказка: для лексиграфического сравнения строк пользуйтесь
    // функцией стандартной библиотеки strcmp(...) (<string.h>).

    /* // --- Пример: до сортировки ---
     * "ybcde"
     * "eedfa"
     * "aaaaaaaa"
     * "*"
     * // ---  а после сортировки:  ---
     * "aaaaaaaa"
     * "eedfa"
     * "ybcde"
    */

    {
        char lines[5][80];
        char *order[5];
        int count = 0, ch;
        /* После числового ввода убираем остаток текущей строки с переводом строки. */
        while ((ch = getchar()) != '\n' && ch != EOF) {}
        puts("4: enter up to 5 lines (max 79 bytes each); * ends input:");
        while (count < 5 && fgets(lines[count], sizeof lines[count], stdin) != NULL) {
            size_t length = strlen(lines[count]);
            if (length > 0 && lines[count][length - 1] == '\n') {
                lines[count][--length] = '\0';
            } else {
                /* При 79 байтах проверяем, окончена ли строка; лишнее отклоняем. */
                ch = getchar();
                if (ch != '\n' && ch != EOF) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    fprintf(stderr, "Line too long; enter it again\n");
                    continue;
                }
            }
            if (strcmp(lines[count], "*") == 0) break;
            order[count] = lines[count];
            ++count;
        }
        /* Переставляем только указатели, сами строки остаются на своих местах. */
        for (int i = 0; i < count - 1; ++i) {
            int minimum = i;
            for (int j = i + 1; j < count; ++j)
                if (strcmp(order[j], order[minimum]) < 0) minimum = j;
            char *temporary = order[i];
            order[i] = order[minimum];
            order[minimum] = temporary;
        }
        puts("4: sorted lines:");
        for (int i = 0; i < count; ++i) puts(order[i]);
        /* strcmp задаёт порядок байтов, не языковые правила русского алфавита. */
    }

    return 0;
}
