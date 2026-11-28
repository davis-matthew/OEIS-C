/*
 * A034652  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 84.
 * https://oeis.org/A034652
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   g.f. = t^42 - 252*t^36*d + 21924*t^30*d^2 - 772128*t^24*d^3 +
 *            9904356*t^18*d^4 - 32033232*t^12*d^5 + 9513504*t^6*d^6 -
 *            424942848*d^7, t = A004016 g.f., d = A007332 g.f.; computed by
 *            truncated power series arithmetic
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static long long A034652_chi3(uint64_t d)
{
    uint64_t r = d % 3;
    if (r == 1) return 1;
    if (r == 2) return -1;
    return 0;
}

static seq_t A034652_t(idx_t n)
{
    if (n == 0) return (seq_t)1;
    long long s = 0;
    uint64_t d;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            s += A034652_chi3(d);
            if (e != d) s += A034652_chi3(e);
        }
    }
    seq_t r = (seq_t)(unsigned long long)s;
    return r * 6;
}

/* dst = x*y truncated to length L */
static void A034652_mul(seq_t *dst, const seq_t *x, const seq_t *y, idx_t L)
{
    for (idx_t i = 0; i < L; i++) {
        seq_t s = 0;
        for (idx_t j = 0; j <= i; j++) s += x[j] * y[i - j];
        dst[i] = s;
    }
}

static seq_t *A034652_cache = NULL;
static idx_t A034652_clen = 0;

static void A034652_build(idx_t L)
{
    /* t series */
    seq_t *t = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i < L; i++) t[i] = A034652_t(i);

    /* d series: d[m] = [x^(m-1)] h^2 */
    seq_t *h = mem_new(seq_t, (size_t)L);
    for (idx_t j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(2 * j + 1);
            v *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    seq_t *d = mem_new(seq_t, (size_t)L);
    for (idx_t m = 1; m < L; m++) {
        idx_t mm = m - 1;
        seq_t s = 0;
        for (idx_t i = 0; i <= mm; i++) s += h[i] * h[mm - i];
        d[m] = s;
    }
    mem_free(h);

    /* T = t^6 */
    seq_t *t2 = mem_new(seq_t, (size_t)L);
    seq_t *t4 = mem_new(seq_t, (size_t)L);
    seq_t *T = mem_new(seq_t, (size_t)L);
    A034652_mul(t2, t, t, L);
    A034652_mul(t4, t2, t2, L);
    A034652_mul(T, t4, t2, L);
    mem_free(t2);
    mem_free(t4);
    mem_free(t);

    /* powers of T */
    seq_t *Tp[8];
    Tp[0] = mem_new(seq_t, (size_t)L);
    Tp[0][0] = 1;
    for (int k = 1; k <= 7; k++) {
        Tp[k] = mem_new(seq_t, (size_t)L);
        A034652_mul(Tp[k], Tp[k - 1], T, L);
    }
    mem_free(T);

    static const unsigned long long coef[8] = {
        1ULL, 252ULL, 21924ULL, 772128ULL, 9904356ULL,
        32033232ULL, 9513504ULL, 424942848ULL
    };

    seq_t *res = mem_new(seq_t, (size_t)L);
    seq_t *dp = mem_new(seq_t, (size_t)L);
    seq_t *tmp = mem_new(seq_t, (size_t)L);
    seq_t *nd = mem_new(seq_t, (size_t)L);
    dp[0] = 1;
    for (int k = 0; k <= 7; k++) {
        A034652_mul(tmp, Tp[7 - k], dp, L);
        seq_t c = (seq_t)coef[k];
        for (idx_t i = 0; i < L; i++) {
            if (k & 1) res[i] -= c * tmp[i];
            else res[i] += c * tmp[i];
        }
        A034652_mul(nd, dp, d, L);
        for (idx_t i = 0; i < L; i++) dp[i] = nd[i];
    }

    for (int k = 0; k <= 7; k++) mem_free(Tp[k]);
    mem_free(dp);
    mem_free(tmp);
    mem_free(nd);
    mem_free(d);

    if (A034652_cache != NULL) mem_free(A034652_cache);
    A034652_cache = res;
    A034652_clen = L;
}

seq_t a(idx_t n)
{
    if (n >= A034652_clen) {
        idx_t L = n + 1;
        if (L < 32) L = 32;
        A034652_build(L);
    }
    return A034652_cache[n];
}
