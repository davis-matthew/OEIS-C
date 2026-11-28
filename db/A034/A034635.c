/*
 * A034635  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 50.
 * https://oeis.org/A034635
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: t(x)^25 - 150*t(x)^19*d(x) + 5400*t(x)^13*d(x)^2 -
 *            31200*t(x)^7*d(x)^3 - 40950*t(x)*d(x)^4, where t(x) = A004016
 *            g.f. and d(x) = A007332 g.f. (d = x*h^2, h = P(x)^3*P(x^3)^3)
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 6, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A034635_chi3(uint64_t d)
{
    uint64_t r = d % 3;
    if (r == 1) return (seq_t)1;
    if (r == 2) return (seq_t)0 - (seq_t)1;
    return (seq_t)0;
}

static seq_t A034635_t(uint64_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t s = 0;
    for (uint64_t d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            s += A034635_chi3(d);
            if (e != d) s += A034635_chi3(e);
        }
    }
    return s * 6;
}

static seq_t *A034635_vec(idx_t len)
{
    return mem_new(seq_t, (size_t)len);
}

/* truncated product of a and b into out, all of length len */
static seq_t *A034635_mul(const seq_t *a, const seq_t *b, idx_t len)
{
    seq_t *o = A034635_vec(len);
    for (idx_t i = 0; i < len; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += a[j] * b[i - j];
        o[i] = s;
    }
    return o;
}

static seq_t A034635_dot(const seq_t *a, const seq_t *b, idx_t n)
{
    seq_t s = 0;
    for (idx_t i = 0; i <= n; i++) s += a[i] * b[n - i];
    return s;
}

seq_t a(idx_t n)
{
    idx_t len = n + 1;
    seq_t *t = A034635_vec(len);
    for (idx_t i = 0; i < len; i++) t[i] = A034635_t(i);

    /* h = P(x)^3 * P(x^3)^3 */
    seq_t *h = A034635_vec(len);
    for (idx_t j = 0; j * (j + 1) / 2 < len; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < len; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(long long)(2 * j + 1);
            v *= (seq_t)(long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    /* d = x * h^2 */
    seq_t *d = A034635_vec(len);
    for (idx_t m = 1; m < len; m++) {
        seq_t s = 0;
        idx_t mm = m - 1;
        for (idx_t i = 0; i <= mm; i++) s += h[i] * h[mm - i];
        d[m] = s;
    }

    seq_t *t2 = A034635_mul(t, t, len);
    seq_t *t4 = A034635_mul(t2, t2, len);
    seq_t *t6 = A034635_mul(t4, t2, len);
    seq_t *t7 = A034635_mul(t6, t, len);
    seq_t *t13 = A034635_mul(t7, t6, len);
    seq_t *t19 = A034635_mul(t13, t6, len);
    seq_t *d2 = A034635_mul(d, d, len);
    seq_t *d3 = A034635_mul(d2, d, len);
    seq_t *d4 = A034635_mul(d2, d2, len);

    seq_t pos = A034635_dot(t19, t6, n);
    pos += (seq_t)5400 * A034635_dot(t13, d2, n);
    seq_t neg = (seq_t)150 * A034635_dot(t19, d, n);
    neg += (seq_t)31200 * A034635_dot(t7, d3, n);
    neg += (seq_t)40950 * A034635_dot(t, d4, n);
    seq_t r = pos - neg;

    mem_free(t); mem_free(h); mem_free(d); mem_free(t2); mem_free(t4);
    mem_free(t6); mem_free(t7); mem_free(t13); mem_free(t19);
    mem_free(d2); mem_free(d3); mem_free(d4);
    return r;
}
