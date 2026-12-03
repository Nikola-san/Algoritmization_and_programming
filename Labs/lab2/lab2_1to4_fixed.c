/*************************************************************
    Практическое занятие №2. Побитовые операторы.
                            Директивы препроцессора.
                            Указатели.
*************************************************************/

#include <math.h>
#include <stdio.h>
#include <limits.h>
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main()
{
    // Задание 1. Побитовая арифметика (and, or, xor, not), сдвиги.
    // 1.1
    {
        int y; // задайте значение y явно или через scanf
        y = 9;

        // С помощью побитовых операторов и операторов сдвига выведите значение "y"
        // в консоль в двоичном виде, например:
        // если y==9, то
        //  а) 0 0 0 0 ...   0 0 1 0 0 1 (количество двоичных цифр зависит от платформы)
        {
            unsigned int value = (unsigned int)y;

        for (unsigned int i = sizeof(value) * CHAR_BIT; i-- > 0;)
            printf("%u ", (value >> i) & 1u);
        printf("\n");
        }

        // б) пропустите незначащие нули -  1 0 0 1
        {
            unsigned int value = (unsigned int)y;
            int started = 0;

            for (unsigned int i = sizeof(value) * CHAR_BIT; i-- > 0;) {
                unsigned int bit = (value >> i) & 1u;
                if (bit != 0)
                    started = 1;
                if (started)
                    printf("%u ", bit);
            }
            if (!started)
                printf("0");
            printf("\n");
        }
    }

    {
        char c = 5;
        c <<= 2;
        c |= 2;
        // c = ?
    }

    // 1.2
    {
        unsigned int y = 1325428482;
        // Переместите все единицы переменной влево, например:
        // было:   0100 1111 0000 0000 0110 1111 0000 0010
        // стало:  1111 1111 1111 0000 0000 0000 0000 0000
        // Реализовать задачу посредством одного цикла

        unsigned int result = 0;
        unsigned int mask = UINT_MAX ^ (UINT_MAX >> 1);

        for (unsigned int bits = y; bits != 0; bits >>= 1) {
            if (bits & 1u) {
                result |= mask;
                mask >>= 1;
            }
        }

        y = result;

        for (unsigned int i = sizeof(y) * CHAR_BIT; i > 0; i--)
            printf("%u ", (y >> (i - 1)) & 1u);

        printf("\n");
    }

    // 1.3 Какие операции следует применить к заданному ниже операнду sNum для
    // того, чтобы переменная sRes приняла требуемое значение?
    // Замечание 1: значения подобраны таким образом, что в каждом случае достаточно
    // использовать один оператор (и при необходимости маску)
    // Замечание 2: посредством оператора xor (подобрав соответствующую маску)
    // можно получить любое значение => этот оператор предполагается использовать
    // в том случае, когда все остальные уже "не спасают"

    {
    short sNum = (short)0x8008;
    short sRes;

    // 0x7ff7
    sRes = ~sNum;
    printf("%04x\n", (unsigned int)(unsigned short)sRes);

    // 0x8ff8
    sRes = sNum | 0x0ff0;
    printf("%04x\n", (unsigned int)(unsigned short)sRes);

    // 0x0008
    sRes = sNum & 0x000f;
    printf("%04x\n", (unsigned int)(unsigned short)sRes);

    // 0x7f08
    sRes = sNum ^ 0xff00;
    printf("%04x\n", (unsigned int)(unsigned short)sRes);

    // 0xf001
    sRes = sNum >> 3;
    printf("%04x\n", (unsigned int)(unsigned short)sRes);

    // 0x0010
    sRes = (unsigned short)sNum << 1;
    printf("%04x\n", (unsigned int)(unsigned short)sRes);
    }

    // ********************************************************
    // Задание 2. Директивы препроцессора

    // 2.1. В заголовочном файле <math.h> определены часто используемые математические
    // константы, например M_PI. Воспользуйтесь этой константой для
    // вычисления площади окружности
    {
        double radius = 2.0;
        printf("S = %.10f\n", M_PI * radius * radius);
    }

    // 2.2.Макросы с параметрами.
    // 2.2.1 Напишите свою макроподстановку AREA, которая вычисляет площадь окружности.
    //  протестируйте написанный макрос для следующих ситуаций:
#define AREA(R) (M_PI * (R) * (R))
    {
        // float l1 = AREA(1 + 2); // должно быть 28.2743...
        // float l2 = 1 / AREA(2); // должно быть 0.07957...
        float l1 = AREA(1 + 2);
        float l2 = 1 / AREA(2);
        printf("%.7f %.7f\n", l1, l2);
    }

    // 2.2.2 определите макрос MIN(A, B)  для вычисления меньшего
    // значения из двух.
#define MIN(A, B) (((A) < (B)) ? (A) : (B))

    /*
        int i = 10, j = 12, k;
        k = MIN(i, j);
        k = MIN(j, i) * 2;
        k = MIN(j, i+3);
    */
    {
        int i = 10, j = 12, k;
        k = MIN(i, j); printf("%d\n", k);
        k = MIN(j, i) * 2; printf("%d\n", k);
        k = MIN(j, i+3); printf("%d\n", k);
    }

    // 2.2.3 определите макрос EXCHANGE(X, Y)  для перестановки
    // двух объектов типа char в памяти местами. Проверьте для приведенного
    // фрагмента. Подумайте, что будет делать макроподстановка, если
    // переставляемые значения разного типа?
#define EXCHANGE(X, Y, type) do { type tmp = (X); (X) = (Y); (Y) = tmp; } while (0)
    /*
        char x1=1, y1=-1;
        EXCHANGE(x1,y1);

        char x2=100, y2=-100;
        EXCHANGE(x2,y2);

    */
    {
        char x1=1, y1=-1;
        EXCHANGE(x1,y1, char);
        printf("%d %d\n", x1, y1);
        char x2=100, y2=-100;
        EXCHANGE(x2,y2, char);
        printf("%d %d\n", x2, y2);

        int a = 2, b = 3;
        EXCHANGE(a, b, int);
    }

    /*
    //2.3. Директивы условной трансляции
    //Выполняя следующий фрагмент, посмотрите, какое
    //значение принимает переменная iNN. Что нужно сделать
    //для того, чтобы результат был равен 0? 1? 2?

int iNN;
#if defined NNN && defined MMM
    iNN = 0;
#elif defined MMM
    iNN = 1;
#elif defined NNN
    iNN = 2;

#else
    iNN = -1;
#endif
*/
    {
        int iNN;
        #if defined NNN && defined MMM
                iNN = 0;
        #elif defined MMM
                iNN = 1;
        #elif defined NNN
                iNN = 2;
        #else
                iNN = -1;
        #endif
                printf("iNN=%d\n", iNN);
    }

    // ********************************************************
    // Задание 3. Заголовочные файлы. Директива #include
    // 3.1.Создайте и подключите к проекту два заголовочных файла first.h и second.h
    // В каждом заголовочном файле объявите перечисление с одинаковыми именами
    // констант, но сопоставьте именованным константам разные значения, например:
    // first.h - enum MyEnum{My1, My2, My3};   second.h - enum MyEnum{My1=5, My2, My3};
    // С помощью директив условной трансляции в DEBUG-версии пользуйтесь значениями
    // констант из first.h, а в RELEASE-версии значениями констант из second.h
#ifdef DEBUG
#include "first.h"
#else
#include "second.h"
#endif
    printf("MyEnum=%d,%d,%d\n", My1, My2, My3);

    // ********************************************************
    // Задание 4. Указатели
    // Объявите объекты разных типов (char, short, long int, ...)
    // и проинициализируйте их.
    // Объявите указатели соответствующих типов и проинициализируйте их
    // адресами заданных объектов.
    // Выполняя задание, с помощью отладчика посмотрите, какие значения
    // будут присвоены переменным-указателям и на что эти указатели
    // "указывают"

    int a = 1;
    int *pa = &a;
    int **paa = &pa;
    **paa = 3;
    char c = 'A';
    short sh = 12;
    long int l = 345;
    double d = 1.5;
    char *pc = &c;
    short *ps = &sh;
    long int *pl = &l;
    double *pd = &d;

}
