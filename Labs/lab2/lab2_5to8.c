#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
#include <errno.h>

int main()
{
    // Задание 5. Арифметика указателей. Операция разыменования указателя.
    // Выполняя задание, следите за изменением значений
    // указателей и значений объектов, на которые они указывают.
    // Интерпретируте наблюдаемые результаты
    {
        int nAr[3] = {2, 1, 5};
        int *pn = &nAr[0];
        (*pn)++; //теперь массив {3, 1, 5}
        pn++; // указатель перемещается на следующий элемент

        char cAr[] = {'A', 'B', 'C', 'D', 'E'};
        char *pc = &cAr[0];
        (*pc) = (*pc) + 5; // к коду символа добавляется 5 => {'F', 'B', 'C', 'D', 'E'}
        pc = pc + 2; // указатель сдвигается на 2 элемента вправо

        double dAr[3] = {1.5, 2.5}; // третий элемент инициализируется нулем
        double *pd1 = &dAr[0];
        double *pd2 = pd1; // оба указателя указывают на первый элемент
        (*pd2) += 2; // элемент увеличивается на 2
        pd2 += 2; // pd2 сдвигается, pd1 нет


        // Объясните результат выполнения операции
        // вычитания двух указателей
        pd1 = &dAr[0];
        pd2 = &dAr[1];
        ptrdiff_t nNumber = pd2 - pd1; // будет 1, тк между эл, на которые они указывают расстояние в 1 элемент
    }

    // Задание 6. Void-указатель.
    // 6a. Выполняя задание, посмотрите, какие значения присваиваются
    // void-указателю. Обратите внимание: средствами отладчика
    // нельзя посмотреть значения, на которые "указывает"
    // void-указатель
    {
        void *pVoid;
        int nObject = 5;
        char cObject = 'A';
        int *pInt = &nObject;
        pVoid = &nObject;
        printf("%d\n", *(int *)pVoid);
        pVoid = &cObject;
        printf("%c\n", *(char *)pVoid);
        pVoid = pInt;
        printf("%d\n", *(int *)pVoid);
        
    }

    /* 6б. Объявите указатель типа void и реализуйте следующую логику.
     * Пользователь вводит с клавиатуры символ. 
     * 1. Если пользователь ввёл символ 'I', аллоцируется динамическая память под ячейку типа `unsigned int`
     * 2. Если пользователь ввёл символ 'C', аллоцируется память под ячейку типа `unsigned char`
     * 3. Если 'S' - `unsigned short`
     * 4. Иначе вывести сообщение об ошибке: неизвестный символ
     * 
     * Не забудьте в конце освободить занятую память
     * */
    {
        void *pVoid = NULL;
        char kind;
        size_t bytes;
        printf("Enter I, C or S: ");
        if (scanf(" %c", &kind) != 1) return 1;
        switch (kind) {
            case 'I': bytes = sizeof(unsigned int); break;
            case 'C': bytes = sizeof(unsigned char); break;
            case 'S': bytes = sizeof(unsigned short); break;
            default: fprintf(stderr, "Unknown symbol\n"); return 1;
        }
        pVoid = malloc(bytes);
        if (pVoid == NULL) { fprintf(stderr, "Allocation failed\n"); return 1; }
        if (kind == 'I') { *(unsigned int *)pVoid = 42u; printf("%u\n", *(unsigned int *)pVoid); }
        if (kind == 'C') { *(unsigned char *)pVoid = 42u; printf("%u\n", (unsigned int)*(unsigned char *)pVoid); }
        if (kind == 'S') { *(unsigned short *)pVoid = 42u; printf("%u\n", (unsigned int)*(unsigned short *)pVoid); }
        free(pVoid);
    }

    // Задание 7. Модификатор const. В каждом из заданий
    // объявите указатель требуемого вида
    {
        // 7a. Указатель является константой.
        int value = 1, other = 2;
        int *const fixedPointer = &value;
        *fixedPointer = 3;

        // 7б. Указываемое значение является константой.
        const int *pointerToConst = &value;
        pointerToConst = &other;

        // 7в. И указатель, и указываемое значение являются константами.
        const int *const fixedPointerToConst = &value;
        printf("%d %d %d\n", *fixedPointer, *pointerToConst, *fixedPointerToConst);

        {
            int x = 1;
            int p = &x;
            int **const pp = &p;

            **pp = 3;

        }
    }

    // Задание 8. Динамические массивы
    // Напишите код, который предлагает пользователю ввести число 'n' с клавиатуры
    // после этого пользователю предлагается ввести ещё 'n' чисел (через пробел в одной строке либо последовательно, как удобнее)
    // нужно записать в динамический массив все числа и вывести в обратном порядке на экран через пробел все неотрицательные числа
    // Пример входа:
    // 5
    // 1 4 3 -1 4
    // Вывод: 4 3 4 1
    //
    // Обратите внимание, что нужно использовать динамический массив, не массив на стеке
    {
        int n;

        printf("Enter n: ");
        if (scanf("%d", &n) != 1 || n < 0)
            return 1;

        if (n > 0) {
            int *array = malloc((size_t)n * sizeof *array);
            if (array == NULL)
                return 1;

            printf("Enter %d integers: ", n);

            for (int i = 0; i < n; i++) {
                if (scanf("%d", &array[i]) != 1) {
                    free(array);
                    return 1;
                }
            }

            for (int i = n - 1; i >= 0; i--) {
                if (array[i] >= 0)
                    printf("%d %d ", array[i], array[n-i-1]);
            }

            free(array);
        }

        printf("\n");
    }

}
