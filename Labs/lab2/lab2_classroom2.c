#include <stdlib.h>
#include <stdio.h>


void foo();
int bar();
int baz(int);

int main()
{
    char* pChar = NULL; // сейчас переменная pChar не указывает на какой-либо объект

    int i = 0;
    int * pi = &i; // & (оператор взятия адреса) указывает на адрес памяти, где хранится i

    int j = 5;
    pi = &j;

    *pi = 4; // (оператор разименования) *<переменная> меняет значение в той ячейке памяти, 
    //где сейчас ххранится значение переменной (все переменные с указанием на ту же ячейку памяти также поменяют значение)

    int s = *pi; //взять значение, на которое указывает pi, и записать его в переменную s (НЕ СВЯЗЫВАЕТ ПЕРЕМЕННЫЕ s и pi)

    int** ppi = &pi;
    int k = **ppi;
    int* piCopy = *pi;

    k++; // k = 5, j = 4

    (**ppi)++;
    //k = 5, j = 5

    int x;
    printf("input a number:\n");
    printf("for example, :%d \n", x); //сколько % стоолько ожидается переменных
    scanf_s("%d", &x); //нужно передать адрес ячейки, в которую будет записано значение

    for (int i = 0; i < x; i++)
    {
        for (int j = 0; j < x; j++)
        {
            print("i=%d j=%d\n", i, j);
        }
    }


    int i = 1, j = -1;
    // arrays
    int intArray[] = {1, 3};
    int anotherIntArray[4] = {-1, -2, 1, 2};
    int yetAnotherIntArray[4] = {1, 2, 3};

    // pointer arithmetic
    // https://www.geeksforgeeks.org/c/pointer-arithmetics-in-c-with-examples/
    int *pa = &intArray[0];
    pa = &intArray[1];
    pa = intArray;
    pa++;
    (*pa)++;

    // constant values and constant pointers
    const int a;
    int const b;
    const int *ptrToConst = &a;
    int const *anotherPtrToConst;
    int *const constPtr;
    const int *const constPtrToConst;

    // dynamic memory
    // https://www.geeksforgeeks.org/c/dynamic-memory-allocation-in-c-using-malloc-calloc-free-and-realloc/
    int *p = (int *)malloc(3 * sizeof(int));
    p[0] = 1;
    p[1] = 0;

    free(p);

    // -------------------------------------------
    // multidimentional arrays
    int mtx[][2] = {{1, 2}, {3, 4}, {5, 6}, {7, 8}};

    unsigned n = 5, m = 6;
    float **dynamicMtx = (float **)malloc(n * sizeof(float *));

    for (int i = 0; i < n; i++)
    {
        dynamicMtx[i] = (float *)malloc(m * sizeof(float));
        free(dynamicMtx[i]);
    }

    free(dynamicMtx);

    // functions
    foo();
    int barResult = bar();
    int bazResult = baz(4);

    return 0;
}

void foo()
{
}

int bar()
{
    return 5;
}

int baz(int x)
{
    return 2 * x + 5;
}
