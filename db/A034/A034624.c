/*
 * A034624  Theta series of extremal 3-modular even lattice in dimension 28.
 * https://oeis.org/A034624
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t^14 - 84*t^8*d + 252*t^2*d^2 ), t = sum
 *            A004016(k) x^k, d = sum A007332(k) x^k
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 7, u64 n <= 17, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static long long A034624_chi3(uint64_t d)
{
    uint64_t r = d % 3;
    if (r == 1) return 1;
    if (r == 2) return -1;
    return 0;
}

static seq_t A034624_t(idx_t n)
{
    if (n == 0) return (seq_t)1;
    long long s = 0;
    uint64_t d;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            s += A034624_chi3(d);
            if (e != d) s += A034624_chi3(e);
        }
    }
    seq_t r = (seq_t)(unsigned long long)s;
    return r * 6;
}

/* out = x*y truncated to len coefficients */
static void A034624_mul(const seq_t *x, const seq_t *y, seq_t *out, idx_t len)
{
    for (idx_t m = 0; m < len; m++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s += x[i] * y[m - i];
        out[m] = s;
    }
}

seq_t a(idx_t n)
{
    idx_t len = n + 1;
    seq_t *T = mem_new(seq_t, (size_t)len);
    seq_t *D = mem_new(seq_t, (size_t)len);
    seq_t *h = mem_new(seq_t, (size_t)len);
    seq_t *T2 = mem_new(seq_t, (size_t)len);
    seq_t *T4 = mem_new(seq_t, (size_t)len);
    seq_t *T8 = mem_new(seq_t, (size_t)len);
    seq_t *T12 = mem_new(seq_t, (size_t)len);
    seq_t *T14 = mem_new(seq_t, (size_t)len);
    seq_t *D2 = mem_new(seq_t, (size_t)len);
    seq_t *B = mem_new(seq_t, (size_t)len);
    seq_t *C = mem_new(seq_t, (size_t)len);

    for (idx_t i = 0; i < len; i++) T[i] = A034624_t(i);

    /* h = P(x)^3 * P(x^3)^3 */
    for (idx_t j = 0; j * (j + 1) / 2 < len; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < len; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t t = (seq_t)(2 * j + 1);
            t *= (seq_t)(2 * k + 1);
            if ((j + k) & 1) h[m] -= t;
            else h[m] += t;
        }
    }
    /* D[m] = [x^(m-1)] h^2 */
    D[0] = 0;
    for (idx_t m = 1; m < len; m++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= m - 1; i++) s += h[i] * h[m - 1 - i];
        D[m] = s;
    }

    A034624_mul(T, T, T2, len);
    A034624_mul(T2, T2, T4, len);
    A034624_mul(T4, T4, T8, len);
    A034624_mul(T8, T4, T12, len);
    A034624_mul(T12, T2, T14, len);
    A034624_mul(D, D, D2, len);
    A034624_mul(T8, D, B, len);
    A034624_mul(T2, D2, C, len);

    seq_t res = T14[n];
    res -= (seq_t)84 * B[n];
    res += (seq_t)252 * C[n];

    mem_free(T); mem_free(D); mem_free(h); mem_free(T2); mem_free(T4);
    mem_free(T8); mem_free(T12); mem_free(T14); mem_free(D2);
    mem_free(B); mem_free(C);
    return res;
}
