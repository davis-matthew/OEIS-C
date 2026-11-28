/*
 * A045656  Number of 2n-bead balanced binary strings, rotationally equivalent
 *          to reverse, complement and reversed complement.
 * https://oeis.org/A045656
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*Sum_{d|n} A023900(n/d)*d*A045674(d) for n > 0, a(0) =
 *            1; A023900(m) = Product_{p|m} (1-p); A045674(0)=1,
 *            A045674(2k)=A045674(k)+2^(k-1), A045674(2k+1)=2^k
 * Range:     u8 n <= 8, u16 n <= 22, u32 n <= 52, u64 n <= 114, u128 n <= 240,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/pow2.h"

static seq_t A045674_f(idx_t d)
{
    if (d == 0) return (seq_t)1;
    if (d & 1) return pow2((d - 1) >> 1);
    idx_t k = d >> 1;
    return A045674_f(k) + pow2(k - 1);
}

/* magnitude of A023900(m) = prod (p-1); sets *neg if sign negative */
static seq_t A023900_mag(idx_t m, bool *neg)
{
    seq_t r = 1;
    bool ng = false;
    if ((m & 1) == 0) {
        ng = !ng;
        while ((m & 1) == 0) m >>= 1;
    }
    for (idx_t p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            r *= (seq_t)(p - 1);
            ng = !ng;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) {
        r *= (seq_t)(m - 1);
        ng = !ng;
    }
    *neg = ng;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    seq_t pos = 0, neg = 0;
    for (idx_t d = 1; d <= n; d++) {
        if (n % d != 0) continue;
        bool ng;
        seq_t mag = A023900_mag(n / d, &ng);
        seq_t term = mag * (seq_t)d * A045674_f(d);
        if (ng) neg += term; else pos += term;
    }
    seq_t s = (pos >= neg) ? (pos - neg) : (neg - pos);
    return (seq_t)2 * s;
}
