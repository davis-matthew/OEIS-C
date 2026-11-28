/*
 * A181348  Denominators of lower triangular matrix T:=log(F), with the matrix
 *          F:=A037027 (Fibonacci convolution matrix).
 * https://oeis.org/A181348
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, tabl
 * Formula:   a(n) = denominator of (log F)(r,m) = sum_{k>=1} (-1)^(k+1)
 *            (F-I)^k (r,m) / k, F = A037027 (unit lower triangular), n =
 *            r(r+1)/2 + m
 * Range:     u8 n <= 16, u16 n <= 65, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 92 terms through n = 91 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A181348_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) r++;
    idx_t m = n - (r * (r + 1)) / 2;
    if (m >= r) return 1;               /* diagonal entry is 0 */

    size_t sz = (size_t)r + 1;
    seq_t *T = mem_new(seq_t, sz * sz);
    seq_t *v = mem_new(seq_t, sz);
    seq_t *w = mem_new(seq_t, sz);
    if (!T || !v || !w) {
        mem_free(T); mem_free(v); mem_free(w);
        return 0;
    }

    /* Build A037027 triangle: T(i,0)=Fib(i+1), T(i,j)=T(i-1,j)+T(i-2,j)+T(i-1,j-1) */
    seq_t fp = 0, fc = 1;
    for (size_t i = 0; i < sz; i++) {
        seq_t nf = fp + fc;
        fp = fc;
        fc = nf;
        T[i * sz + 0] = fp;             /* Fib(i+1) */
        for (size_t j = 1; j <= i; j++) {
            seq_t x = 0;
            if (i >= 1) x = x + T[(i - 1) * sz + j] + T[(i - 1) * sz + j - 1];
            if (i >= 2) x = x + T[(i - 2) * sz + j];
            T[i * sz + j] = x;
        }
    }
    /* N = F - I : zero the diagonal */
    for (size_t i = 0; i < sz; i++) T[i * sz + i] = 0;

    size_t K = (size_t)(r - m);
    size_t mm = (size_t)m;

    seq_t L = 1;
    for (size_t k = 2; k <= K; k++) {
        seq_t g = A181348_gcd(L, (seq_t)k);
        L = L / g * (seq_t)k;
    }

    for (size_t i = 0; i < sz; i++) v[i] = 0;
    v[mm] = 1;

    seq_t pos = 0, neg = 0;
    for (size_t k = 1; k <= K; k++) {
        for (size_t i = 0; i < sz; i++) {
            seq_t s = 0;
            for (size_t j = 0; j < i; j++) s = s + T[i * sz + j] * v[j];
            w[i] = s;
        }
        seq_t *tmp = v; v = w; w = tmp;
        seq_t term = v[(size_t)r] * (L / (seq_t)k);
        if (k & 1) pos = pos + term; else neg = neg + term;
    }

    seq_t num = (pos >= neg) ? (pos - neg) : (neg - pos);
    seq_t res;
    if (num == 0) {
        res = 1;
    } else {
        seq_t g = A181348_gcd(num, L);
        res = L / g;
    }
    mem_free(T); mem_free(v); mem_free(w);
    return res;
}
