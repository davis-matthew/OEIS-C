/*
 * A153344  Limit_{n->oo} A055830^n.
 * https://oeis.org/A153344
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = v(n), where v(0)=1 and v(i) = Sum_{j<i} T(i,j)*v(j) for
 *            i>=1 (the fixed column vector of the lower-triangular matrix T =
 *            A055830, i.e. T*v = v); T(i,0)=Fibonacci(i+1), T(i,i)=0 for
 *            i>=1, T(i,j)=T(i-1,j-1)+T(i-1,j)+T(i-2,j)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 14, u64 n <= 24, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *cA = NULL;   /* row i-1 of T */
static seq_t *cB = NULL;   /* row i-2 of T (reused for row i) */
static seq_t *cV = NULL;   /* computed v values */
static size_t cCap = 0;
static size_t cCount = 0;  /* v[0..cCount-1] computed */
static seq_t cFprev, cFcur;

static void cgrow(size_t need)
{
    if (cCap > need) return;
    size_t nc = cCap ? cCap : 16;
    while (nc <= need) nc <<= 1;
    seq_t *a = mem_new(seq_t, nc);
    seq_t *b = mem_new(seq_t, nc);
    seq_t *v = mem_new(seq_t, nc);
    for (size_t i = 0; i < cCap; ++i) {
        a[i] = cA[i];
        b[i] = cB[i];
        v[i] = cV[i];
    }
    if (cCap) {
        mem_free(cA);
        mem_free(cB);
        mem_free(cV);
    }
    cA = a; cB = b; cV = v; cCap = nc;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    cgrow(N + 2);
    if (cCount == 0) {
        cA[0] = (seq_t)1;      /* row 0 */
        cV[0] = (seq_t)1;
        cFprev = (seq_t)1;     /* F(1) */
        cFcur = (seq_t)1;      /* F(2) */
        cCount = 1;
    }
    while (cCount <= N) {
        size_t i = cCount;
        /* new row i written in place into cB (row i-2) */
        cB[0] = cFcur;         /* F(i+1) */
        for (size_t k = 1; k < i; ++k)
            cB[k] = cA[k - 1] + cA[k] + cB[k];
        cB[i] = (seq_t)0;
        seq_t s = (seq_t)0;
        for (size_t j = 0; j < i; ++j)
            s += cB[j] * cV[j];
        cV[i] = s;
        seq_t *t = cA; cA = cB; cB = t;
        seq_t nf = cFprev + cFcur;
        cFprev = cFcur;
        cFcur = nf;
        cCount = i + 1;
    }
    return cV[N];
}
