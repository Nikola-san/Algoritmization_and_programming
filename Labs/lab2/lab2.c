/* C17. Build: gcc -std=c17 -Wall -Wextra -Wpedantic -Werror lab2.c -o lab2 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <inttypes.h>
#include <limits.h>
#include <stddef.h>
#include <errno.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>
#include <math.h>
_Static_assert(UINT_MAX >= 0xffffffffu, "Examples require unsigned int with at least 32 value bits");
#ifdef DEBUG
#include "first.h"
#else
#include "second.h"
#endif
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define AREA(R) (M_PI * (R) * (R))
#define MIN(A, B) (((A) < (B)) ? (A) : (B))
/* Arguments must be char lvalues without side effects. */
#define EXCHANGE(X, Y) do { char lab2_swap_tmp = (X); (X) = (Y); (Y) = lab2_swap_tmp; } while (0)

/* Count value bits: sizeof * CHAR_BIT can include padding. */
static unsigned width_uint(void) {
    unsigned w = 0;
    for (unsigned v = UINT_MAX; v != 0; v >>= 1) ++w;
    return w;
}
static void binary(unsigned y, int compact) {
    int started = !compact;
    for (unsigned i = width_uint(); i-- > 0;) {
        unsigned bit = (y >> i) & 1u;
        if (bit) started = 1;
        if (started) putchar((int)('0' + bit));
    }
    if (!started) putchar('0');
    putchar('\n');
}
/* One loop, including the all-ones case, without shift by width. */
static unsigned pack_left(unsigned y) {
    unsigned result = 0, mask = UINT_MAX ^ (UINT_MAX >> 1);
    for (; y != 0; y >>= 1) {
        if (y & 1u) { result |= mask; mask >>= 1; }
    }
    return result;
}
static void task1(void) {
    int y = 9;
    puts("1.1 y=9:"); binary((unsigned)y, 0); binary((unsigned)y, 1);
    printf("1.2 0x4f006f02 -> 0x%08x\n", pack_left(0x4f006f02u));
    /* Use unsigned arithmetic and explicitly retain the low 16 bits. */
    unsigned s = 0x8008u;
    unsigned r[] = { (~s) & 0xffffu, s | 0x0ff0u, s & 0x000fu,
                     s ^ 0xff00u, (s >> 3) | 0xe000u, (s << 1) & 0xffffu };
    puts("1.3:");
    for (size_t i = 0; i < sizeof r / sizeof r[0]; ++i) printf("0x%04x\n", r[i]);
    puts("For f001: sign-extended arithmetic right shift by 3 on common platforms.");
    printf("Portable 16-bit emulation: 0x%04x\n", (s >> 3) | 0xe000u);
}
static void task2(void) {
    printf("2.1 S(r=2)=%.10f\n", M_PI * 2 * 2);
    float l1 = (float)AREA(1 + 2), l2 = (float)(1 / AREA(2));
    printf("2.2 AREA: %.7f %.7f\n", (double)l1, (double)l2);
    int i = 10, j = 12;
    printf("MIN: %d %d %d\n", MIN(i,j), MIN(j,i)*2, MIN(j,i+3));
    char x1 = 1, y1 = -1, x2 = 100, y2 = -100;
    EXCHANGE(x1,y1); EXCHANGE(x2,y2);
    printf("EXCHANGE: %d %d; %d %d; CHAR_MIN=%d\n", x1,y1,x2,y2,CHAR_MIN);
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
    printf("2.3 iNN=%d\n", iNN);
}
static void task4(void) {
    char c = 'A'; short s = 12; long l = 345; int a = 1; double d = 1.5;
    char *pc = &c; short *ps = &s; long *pl = &l; int *pa = &a; double *pd = &d;
    printf("4 char: %p=%c short: %p=%d long: %p=%ld\n", (void*)pc,*pc,(void*)ps,*ps,(void*)pl,*pl);
    printf("int: %p=%d double: %p=%.1f\n", (void*)pa,*pa,(void*)pd,*pd);
}
static void task5(void) {
    int nAr[3] = {2,1,5}; int *pn = nAr; (*pn)++; pn++;
    char cAr[] = {'A','B','C','D','E'}; char *pc = cAr; *pc = (char)(*pc + 5); pc += 2;
    double dAr[3] = {1.5,2.5}; double *pd1 = dAr, *pd2 = pd1; *pd2 += 2; pd2 += 2;
    printf("5 nAr[0]=%d pn-index=%td *pn=%d\n",nAr[0],pn-nAr,*pn);
    printf("cAr[0]=%c pc-index=%td *pc=%c\n",cAr[0],pc-cAr,*pc);
    printf("dAr[0]=%.1f pd2-index=%td *pd2=%.1f\n",dAr[0],pd2-dAr,*pd2);
    pd1 = &dAr[0]; pd2 = &dAr[1];
    ptrdiff_t difference = pd2-pd1;
    printf("%p %p difference=%td\n",(void*)pd1,(void*)pd2,difference);
}
static int task6(char kind) {
    int nObject = 5; char cObject = 'A'; int *pInt = &nObject;
    void *pVoid = &nObject; printf("6a int=%d\n",*(int*)pVoid);
    pVoid = &cObject; printf("6a char=%c\n",*(char*)pVoid);
    pVoid = pInt; printf("6a int=%d\n",*(int*)pVoid);
    size_t bytes;
    switch (kind) {
        case 'I': bytes = sizeof(unsigned int); break;
        case 'C': bytes = sizeof(unsigned char); break;
        case 'S': bytes = sizeof(unsigned short); break;
        default: fputs("Unknown type (use I, C or S)\n",stderr); return 1;
    }
    pVoid = malloc(bytes);
    if (!pVoid) { fputs("Allocation failed\n",stderr); return 1; }
    switch (kind) {
        case 'I': *(unsigned int*)pVoid = 42u; printf("I=%u\n",*(unsigned int*)pVoid); break;
        case 'C': *(unsigned char*)pVoid = 42u; printf("C=%u\n",(unsigned)*(unsigned char*)pVoid); break;
        case 'S': *(unsigned short*)pVoid = 42u; printf("S=%u\n",(unsigned)*(unsigned short*)pVoid); break;
    }
    free(pVoid); return 0;
}
static void task7(void) {
    int a = 1, b = 2;
    int *const p = &a;             /* fixed pointer, mutable object */
    const int *q = &a;             /* movable pointer, read-only access */
    const int *const r = &a;       /* fixed pointer, read-only access */
    *p = 3; q = &b;
    printf("7 *p=%d *q=%d *r=%d\n",*p,*q,*r);
}
/* Whitespace-separated bounded tokens; reject overlong input instead of truncating. */
static int token(char *s, size_t cap) {
    int c; size_t n = 0; int overflow = 0;
    do { c = getchar(); } while (c != EOF && isspace((unsigned char)c));
    if (c == EOF) return 0;
    do {
        if (n + 1 < cap) s[n++] = (char)c; else overflow = 1;
        c = getchar();
    } while (c != EOF && !isspace((unsigned char)c));
    s[n] = '\0'; return overflow ? -1 : 1;
}
static int task8(void) {
    char buf[128], *end; size_t n;
    puts("Enter n, then n integers:");
    if (token(buf,sizeof buf) != 1 || buf[0] == '-') goto invalid;
    errno = 0; uintmax_t count = strtoumax(buf,&end,10);
    if (errno || end == buf || *end || count > SIZE_MAX / sizeof(int)) goto invalid;
    n = (size_t)count;
    if (n == 0) { putchar('\n'); return 0; }
    int *a = malloc(n * sizeof *a);
    if (!a) { fputs("Allocation failed\n",stderr); return 1; }
    for (size_t i = 0; i < n; ++i) {
        if (token(buf,sizeof buf) != 1) { free(a); goto invalid; }
        errno = 0; intmax_t v = strtoimax(buf,&end,10);
        if (errno || end == buf || *end || v < INT_MIN || v > INT_MAX) { free(a); goto invalid; }
        a[i] = (int)v;
    }
    int first = 1;
    for (size_t i = n; i-- > 0;) if (a[i] >= 0) {
        printf("%s%d",first ? "" : " ",a[i]); first = 0;
    }
    putchar('\n'); free(a); return 0;
invalid:
    fputs("Invalid input\n",stderr); return 1;
}
static void checks(void) {
    assert(pack_left(0) == 0);
    assert(pack_left(1) == (UINT_MAX ^ (UINT_MAX >> 1)));
    assert(pack_left(UINT_MAX) == UINT_MAX);
    for (unsigned v = 0; v < 65536u; ++v) {
        unsigned a = v, b = pack_left(v), ca = 0, cb = 0;
        while (a) { ca += a & 1u; a >>= 1; }
        while (b) { cb += b & 1u; b >>= 1; }
        assert(ca == cb);
        unsigned inv = ~pack_left(v);
        assert((inv & (inv + 1u)) == 0);
    }
    assert(fabs(AREA(1+2) - 28.274333882308138) < 1e-12);
    assert(MIN(12,10)*2 == 20);
    puts("Self-checks passed");
}
int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1],"8") == 0) return task8();
    if (argc == 2 && strcmp(argv[1],"6") == 0) {
        char s[128]; puts("Enter I, C or S:");
        if (token(s,sizeof s) != 1 || s[1] != '\0') return 1;
        return task6(s[0]);
    }
    checks(); task1(); task2();
    printf("3 MyEnum=%d,%d,%d\n",My1,My2,My3);
    task4(); task5(); (void)task6('I'); task7(); return 0;
}
