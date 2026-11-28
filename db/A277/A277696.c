/*
 * A277696  Permutation of natural numbers: a(1) = 1; a(2n) = A277817(1+a(n)),
 *          a(2n+1) = A277816(a(n)).
 * https://oeis.org/A277696
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(1) = 1; a(2n) = A277817(1+a(n)), a(2n+1) = A277816(a(n));
 *            computed by walking the binary digits of n, with A264977
 *            tabulated: A(0)=0, A(1)=1, A(2m)=2A(m), A(2m+1)=A(m) XOR A(m+1)
 * Range:     u8 n <= 35, u16 n <= 287, u32 n <= 1024, u64 n <= 1024,
 *            u128 n <= 1024, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef struct { uint64_t v; uint64_t i; } A277696_pr;

static uint64_t *A277696_T = 0;
static uint64_t A277696_M = 0;
static uint64_t *A277696_F = 0;
static uint64_t A277696_C = 0;

static int A277696_cmp(const void *x, const void *y)
{
    const A277696_pr *p = (const A277696_pr *)x;
    const A277696_pr *q = (const A277696_pr *)y;
    if (p->v < q->v) return -1;
    if (p->v > q->v) return 1;
    if (p->i < q->i) return -1;
    if (p->i > q->i) return 1;
    return 0;
}

static void A277696_build(uint64_t M)
{
    uint64_t k, c;
    uint64_t *T = (uint64_t *)malloc(M * sizeof(uint64_t));
    A277696_pr *ord = (A277696_pr *)malloc(M * sizeof(A277696_pr));
    unsigned char *flag = (unsigned char *)calloc(M, 1);
    T[0] = 0;
    T[1] = 1;
    for (k = 2; k < M; k++) {
        if ((k & 1) == 0) T[k] = T[k >> 1] << 1;
        else T[k] = T[k >> 1] ^ T[(k >> 1) + 1];
    }
    for (k = 0; k < M; k++) { ord[k].v = T[k]; ord[k].i = k; }
    qsort(ord, (size_t)M, sizeof(A277696_pr), A277696_cmp);
    c = 0;
    for (k = 0; k < M; k++) {
        if (k == 0 || ord[k - 1].v != ord[k].v) { flag[ord[k].i] = 1; c++; }
    }
    free(A277696_F);
    free(A277696_T);
    A277696_F = (uint64_t *)malloc((c ? c : 1) * sizeof(uint64_t));
    c = 0;
    for (k = 0; k < M; k++) if (flag[k]) A277696_F[c++] = k;
    A277696_C = c;
    A277696_T = T;
    A277696_M = M;
    free(flag);
    free(ord);
}

static uint64_t A277696_first(uint64_t j)
{
    const uint64_t LIMIT = 1ULL << 26;
    if (A277696_M == 0) A277696_build(1024);
    while (A277696_C <= j) {
        if (A277696_M >= LIMIT) return 0;
        A277696_build(A277696_M * 2);
    }
    return A277696_F[j];
}

static uint64_t A277696_next(uint64_t n)
{
    const uint64_t LIMIT = 1ULL << 26;
    uint64_t k;
    if (A277696_M == 0) A277696_build(1024);
    if (n == 0) return 0;
    while (A277696_M <= n + 1) {
        if (A277696_M >= LIMIT) return 0;
        A277696_build(A277696_M * 2);
    }
    k = n + 1;
    for (;;) {
        uint64_t target = A277696_T[n];
        for (; k < A277696_M; k++)
            if (A277696_T[k] == target) return k;
        if (A277696_M >= LIMIT) return 0;
        A277696_build(A277696_M * 2);
    }
}

seq_t a(idx_t n)
{
    uint64_t m = 1;
    int top = 63;
    int b;
    if (n <= 1) return (seq_t)1;
    while (!((uint64_t)n >> top)) top--;
    for (b = top - 1; b >= 0; b--) {
        if (((uint64_t)n >> b) & 1) m = A277696_next(m);
        else m = A277696_first(m + 1);
    }
    return (seq_t)m;
}
