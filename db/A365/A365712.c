/*
 * A365712  Sum of balanced ternary enumeration of integers (A117966) and its
 *          Dirichlet inverse.
 * https://oeis.org/A365712
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A117966(n) + B(n), where B = A365711 is the Dirichlet
 *            inverse of A117966: B(1) = 1, B(n) = -Sum_{d|n, d>1}
 *            A117966(d)*B(n/d)
 * Range:     i8 n <= 83, i16 n <= 2659, i32 n <= 19683, i64 n <= 19683,
 *            i128 n <= 19683, big any n
 * Validated: full, pass, 19683 terms through n = 19683 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A117966_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;
    seq_t base = A117966_a(n / 3);
    int d = (int)(n % 3);
    if (d == 0) return base * (seq_t)3;
    if (d == 1) return base * (seq_t)3 + (seq_t)1;
    return base * (seq_t)3 - (seq_t)1;
}

static int A365712_cmp(const void *x, const void *y)
{
    idx_t p = *(const idx_t *)x, q = *(const idx_t *)y;
    return (p > q) - (p < q);
}

static size_t A365712_find(const idx_t *v, size_t cnt, idx_t key)
{
    size_t lo = 0, hi = cnt;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (v[mid] < key) lo = mid + 1; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    /* collect divisors */
    size_t cap = 64, cnt = 0;
    idx_t *dv = (idx_t *)malloc(cap * sizeof(idx_t));
    for (idx_t i = 1; i <= n / i; i++) {
        if (n % i == 0) {
            if (cnt + 2 > cap) {
                cap *= 2;
                dv = (idx_t *)realloc(dv, cap * sizeof(idx_t));
            }
            dv[cnt++] = i;
            if (i != n / i) dv[cnt++] = n / i;
        }
    }
    qsort(dv, cnt, sizeof(idx_t), A365712_cmp);

    seq_t *A = mem_new(seq_t, cnt);
    seq_t *B = mem_new(seq_t, cnt);
    for (size_t i = 0; i < cnt; i++) A[i] = A117966_a(dv[i]);

    for (size_t i = 0; i < cnt; i++) {
        idx_t d = dv[i];
        if (d == 1) { B[i] = (seq_t)1; continue; }
        seq_t s = (seq_t)0;
        for (size_t j = 1; j <= i; j++) {
            idx_t e = dv[j];
            if (d % e == 0) {
                size_t k = A365712_find(dv, cnt, d / e);
                s += A[j] * B[k];
            }
        }
        B[i] = -s;
    }
    seq_t res = A[cnt - 1] + B[cnt - 1];
    mem_free(A);
    mem_free(B);
    free(dv);
    return res;
}
