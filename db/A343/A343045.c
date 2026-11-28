/*
 * A343045  a(0) = 0 and for any n > 0, a(n) = A343044(a(n-1), n).
 * https://oeis.org/A343045
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k>=0} min(floor(n/P(k)), p_{k+1}-1) * P(k), where
 *            P(k) = A002110(k) is the k-th primorial and p_{k+1} the (k+1)-th
 *            prime (digitwise maximum of the primorial-base digits of 0..n);
 *            a(0) = 0
 * Range:     u8 n <= 209, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t result = 0;
    idx_t w = 1;          /* current primorial weight */
    uint64_t p = 2;       /* base of current position */
    while (w <= n) {
        idx_t q = n / w;
        idx_t d = (q < (idx_t)(p - 1)) ? q : (idx_t)(p - 1);
        result += (seq_t)d * (seq_t)w;
        if (w > n / (idx_t)p) break;
        w *= (idx_t)p;
        /* next prime */
        uint64_t c = p + 1;
        for (;; ++c) {
            bool ok = true;
            for (uint64_t t = 2; t * t <= c; ++t) {
                if (c % t == 0) { ok = false; break; }
            }
            if (ok) break;
        }
        p = c;
    }
    return result;
}
