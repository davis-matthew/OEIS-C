/*
 * A027532  Second column of A027517.
 * https://oeis.org/A027532
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   A = B^3 with B[i,j] = A008284(i,j)/p(i) (p = partition numbers),
 *            computed as exact fractions; row n of A is put over its common
 *            denominator D(n) = lcm_k den(A[n,k]); a(n) = A[n,2]*D(n) (the
 *            numerator of the second column of the triangle A027517)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 11, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

typedef struct { seq_t n, d; } A027532_frac;

static seq_t A027532_gcd(seq_t x, seq_t y)
{
    while (y != 0) { seq_t t = x % y; x = y; y = t; }
    return x;
}

static A027532_frac A027532_make(seq_t n, seq_t d)
{
    A027532_frac r;
    if (n == 0) { r.n = 0; r.d = 1; return r; }
    seq_t g = A027532_gcd(n, d);
    if (g > 1) { n = n / g; d = d / g; }
    r.n = n; r.d = d;
    return r;
}

static A027532_frac A027532_add(A027532_frac a, A027532_frac b)
{
    if (a.n == 0) return b;
    if (b.n == 0) return a;
    seq_t g = A027532_gcd(a.d, b.d);
    seq_t ad = a.d / g, bd = b.d / g;
    seq_t s = a.n * bd + b.n * ad;
    seq_t h = A027532_gcd(s, g);
    A027532_frac r;
    if (h > 1) { s = s / h; g = g / h; }
    r.n = s;
    r.d = ad * bd * g;
    return r;
}

static A027532_frac A027532_mul(A027532_frac a, A027532_frac b)
{
    A027532_frac r;
    if (a.n == 0 || b.n == 0) { r.n = 0; r.d = 1; return r; }
    seq_t g1 = A027532_gcd(a.n, b.d);
    seq_t g2 = A027532_gcd(b.n, a.d);
    r.n = (a.n / g1) * (b.n / g2);
    r.d = (a.d / g2) * (b.d / g1);
    return r;
}

seq_t a(idx_t n)
{
    if (n < 2) return 0;
    size_t N = (size_t)n;
    size_t W = N + 1;
    seq_t *T = mem_new(seq_t, W * W);
    seq_t *P = mem_new(seq_t, W);

    /* T(r,k): partitions of r into exactly k parts */
    T[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        for (size_t k = 1; k <= r; ++k) {
            seq_t v = T[(r - 1) * W + (k - 1)];
            v = v + T[(r - k) * W + k];
            T[r * W + k] = v;
        }
    }
    for (size_t r = 0; r <= N; ++r) {
        seq_t s = 0;
        for (size_t k = 0; k <= r; ++k) s = s + T[r * W + k];
        P[r] = s;
    }

    A027532_frac *r0 = (A027532_frac *)mem_new(A027532_frac, W);
    A027532_frac *r1 = (A027532_frac *)mem_new(A027532_frac, W);
    A027532_frac *r2 = (A027532_frac *)mem_new(A027532_frac, W);

    /* r0 = row n of B */
    for (size_t k = 1; k <= N; ++k)
        r0[k] = A027532_make(T[N * W + k], P[N]);

    /* r1 = r0 * B */
    for (size_t i = 1; i <= N; ++i) {
        A027532_frac s; s.n = 0; s.d = 1;
        for (size_t j = i; j <= N; ++j)
            s = A027532_add(s, A027532_mul(r0[j], A027532_make(T[j * W + i], P[j])));
        r1[i] = s;
    }
    /* r2 = r1 * B  (row n of B^3) */
    for (size_t k = 1; k <= N; ++k) {
        A027532_frac s; s.n = 0; s.d = 1;
        for (size_t i = k; i <= N; ++i)
            s = A027532_add(s, A027532_mul(r1[i], A027532_make(T[i * W + k], P[i])));
        r2[k] = s;
    }

    /* multiplier m = lcm_k(den_k) / den_2 = lcm_k( den_k / gcd(den_k, den_2) ) */
    seq_t d2 = r2[2].d;
    seq_t m = 1;
    for (size_t k = 1; k <= N; ++k) {
        if (r2[k].n == 0) continue;
        seq_t t = r2[k].d / A027532_gcd(r2[k].d, d2);
        seq_t g = A027532_gcd(m, t);
        m = m * (t / g);
    }

    seq_t res = r2[2].n * m;
    mem_free(r0);
    mem_free(r1);
    mem_free(r2);
    mem_free(T);
    mem_free(P);
    return res;
}
