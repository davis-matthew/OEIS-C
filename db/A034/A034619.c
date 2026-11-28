/*
 * A034619  Theta series of extremal 3-modular even lattice in dimension 18.
 * https://oeis.org/A034619
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t(x)^9 - 54*t(x)^3*d(x) ), t = g.f. of A004016, d
 *            = g.f. of A007332 (d = x*P(x)^6*P(x^3)^6)
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 14, u64 n <= 19, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A034619_chi_sum(idx_t n)
{
    if (n == 0) return (seq_t)1;
    long long s = 0;
    for (uint64_t d = 1; d * d <= (uint64_t)n; d++) {
        if ((uint64_t)n % d == 0) {
            uint64_t e = (uint64_t)n / d;
            uint64_t r = d % 3;
            if (r == 1) s += 1; else if (r == 2) s -= 1;
            if (e != d) {
                r = e % 3;
                if (r == 1) s += 1; else if (r == 2) s -= 1;
            }
        }
    }
    return (seq_t)(long long)s * 6;
}

static void A034619_mul(const seq_t *x, const seq_t *y, idx_t L, seq_t *out)
{
    for (idx_t k = 0; k < L; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= k; i++) s += x[i] * y[k - i];
        out[k] = s;
    }
}

seq_t a(idx_t n)
{
    idx_t L = n + 1;
    seq_t *t = mem_new(seq_t, (size_t)L);
    seq_t *h = mem_new(seq_t, (size_t)L);
    seq_t *d = mem_new(seq_t, (size_t)L);
    seq_t *t2 = mem_new(seq_t, (size_t)L);
    seq_t *t3 = mem_new(seq_t, (size_t)L);
    seq_t *t6 = mem_new(seq_t, (size_t)L);
    seq_t *h2 = mem_new(seq_t, (size_t)L);

    for (idx_t i = 0; i < L; i++) t[i] = A034619_chi_sum(i);

    /* h = P(x)^3 * P(x^3)^3 */
    for (idx_t j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(long long)(2 * j + 1);
            v *= (seq_t)(long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v; else h[m] += v;
        }
    }
    A034619_mul(h, h, L, h2);
    d[0] = 0;
    for (idx_t k = 1; k < L; k++) d[k] = h2[k - 1];

    A034619_mul(t, t, L, t2);
    A034619_mul(t2, t, L, t3);
    A034619_mul(t3, t3, L, t6);

    seq_t t9 = 0, cross = 0;
    for (idx_t i = 0; i <= n; i++) {
        t9 += t6[i] * t3[n - i];
        cross += t3[i] * d[n - i];
    }
    seq_t r = t9 - cross * 54;

    mem_free(t); mem_free(h); mem_free(d); mem_free(t2);
    mem_free(t3); mem_free(t6); mem_free(h2);
    return r;
}
