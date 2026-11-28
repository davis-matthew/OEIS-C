/*
 * A168593  G.f.: exp( Sum_{n>=1} A132303(n)*x^n/n ), where A132303(n) = sum
 *          of the cubes of the trinomial coefficients in row n of triangle
 *          A027907.
 * https://oeis.org/A168593
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1, n*a(n) = Sum_{k=1..n} A132303(k)*a(n-k), where *
 *            A132303(k) = Sum_{j=0..2k} T(k,j)^3 and T(k,j) = [x^j]
 *            (1+x+x^2)^k. * Each product is divided by n through its quotient
 *            and remainder, * so no intermediate value is larger than about
 *            a(n)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 15, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

/* x*y = q*m + r with 0 <= r < m, without forming x*y */
static void A168593_muldm(seq_t x, seq_t y, seq_t m, seq_t *q, seq_t *r)
{
    seq_t xq = x / m, xr = x % m;
    seq_t yq = y / m, yr = y % m;
    seq_t p = xr * yr;
    *q = xq * y + xr * yq + p / m;
    *r = p % m;
}

static void A168593_acc(seq_t *Q, seq_t *R, seq_t q, seq_t r, seq_t m)
{
    *Q += q;
    *R += r;
    if (*R >= m) {
        *Q += *R / m;
        *R = *R % m;
    }
}

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    size_t N = (size_t)n;
    /* row i of trinomial triangle stored at offset i*i, length 2i+1 */
    seq_t *tri = mem_new(seq_t, (N + 1) * (N + 1));
    seq_t *c   = mem_new(seq_t, N + 1);

    tri[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        seq_t *prev = tri + (i - 1) * (i - 1);
        seq_t *cur  = tri + i * i;
        size_t plen = 2 * i - 1;
        for (size_t j = 0; j <= 2 * i; ++j) {
            seq_t v = (seq_t)0;
            if (j < plen) v += prev[j];
            if (j >= 1 && j - 1 < plen) v += prev[j - 1];
            if (j >= 2 && j - 2 < plen) v += prev[j - 2];
            cur[j] = v;
        }
    }

    c[0] = (seq_t)1;
    for (size_t m = 1; m <= N; ++m) {
        seq_t M = (seq_t)(idx_t)m;
        seq_t Q = (seq_t)0, R = (seq_t)0;
        for (size_t k = 1; k <= m; ++k) {
            /* b(k) = bq*M + br */
            seq_t bq = (seq_t)0, br = (seq_t)0;
            seq_t *row = tri + k * k;
            for (size_t j = 0; j <= 2 * k; ++j) {
                seq_t t = row[j];
                seq_t q, r;
                A168593_muldm(t * t, t, M, &q, &r);
                A168593_acc(&bq, &br, q, r, M);
            }
            seq_t cv = c[m - k];
            seq_t q2, r2;
            A168593_muldm(br, cv, M, &q2, &r2);
            A168593_acc(&Q, &R, bq * cv + q2, r2, M);
        }
        c[m] = Q;
    }

    seq_t res = c[N];
    mem_free(tri);
    mem_free(c);
    return res;
}
