#include <stdio.h>
#include <stdlib.h>

static void foo(void) {}
static int bar(void) { return 5; }
static int baz(int x) { return 2*x + 5; } /* caller keeps result in int range */

int main(void) {
    int i = 0, j = 5;
    int *pi = &i; pi = &j; *pi = 4;
    int s = *pi;
    int **ppi = &pi;
    int k = **ppi;
    int *piCopy = pi;
    k++; (**ppi)++;
    printf("i=%d j=%d s=%d k=%d *piCopy=%d\n",i,j,s,k,*piCopy);
    /* Input parsing and range checks are implemented in lab2.c, task8. */
    int intArray[] = {1,3}; int *pa = intArray; pa++; (*pa)++;
    printf("array=%d,%d\n",intArray[0],intArray[1]);
    const int a = 10, b = 20;
    const int *ptrToConst = &a;
    int *const constPtr = &j;
    const int *const constPtrToConst = &b;
    printf("const=%d,%d,%d\n",*ptrToConst,*constPtr,*constPtrToConst);
    int *p = malloc(3 * sizeof *p);
    if (!p) return EXIT_FAILURE;
    p[0] = 1; p[1] = 0; p[2] = 2;
    printf("heap=%d,%d,%d\n",p[0],p[1],p[2]); free(p);
    size_t n = 5, m = 6;
    float **matrix = calloc(n,sizeof *matrix);
    if (!matrix) return EXIT_FAILURE;
    size_t row = 0;
    for (; row < n; ++row) {
        matrix[row] = calloc(m,sizeof *matrix[row]);
        if (!matrix[row]) break;
    }
    if (row != n) {
        while (row > 0) free(matrix[--row]);
        free(matrix); return EXIT_FAILURE;
    }
    /* calloc clears bytes; assign explicitly before using a floating value. */
    for (size_t r = 0; r < n; ++r)
        for (size_t c = 0; c < m; ++c) matrix[r][c] = (float)(r*m+c);
    printf("matrix[4][5]=%.1f\n",(double)matrix[4][5]);
    for (size_t r = 0; r < n; ++r) free(matrix[r]);
    free(matrix);
    foo(); printf("bar=%d baz(4)=%d\n",bar(),baz(4));
    return EXIT_SUCCESS;
}
