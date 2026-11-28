/*
 * A378772  Number of weakly decreasing sequences of positive integers [p1,
 *          p2, ..., p_k] satisfying n = (1 + p1*(1 + p2*(... (1 + p_k)
 *          ...))).
 * https://oeis.org/A378772
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = C(n, infinity), C(1, b) = 1, C(m, b) = sum over p | m-1,
 *            1 <= p <= b, of C((m-1)/p, p): the first term p1 divides n-1 and
 *            the rest represents (n-1)/p1 with terms <= p1
 * Range:     u8 n <= 5460, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* (The old code was off by one from a(1147) on.) */
static uint64_t A378772_C(uint64_t m, uint64_t b)
{
    uint64_t r = 0, p, q;
    if (m == 1) return 1;
    q = m - 1;
    for (p = 1; p * p <= q; p++) {
        if (q % p) continue;
        if (p <= b) r += A378772_C(q / p, p);
        if (q / p != p && q / p <= b) r += A378772_C(p, q / p);
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)(n == 1 ? 1 : 0);
    return (seq_t)A378772_C((uint64_t)n, (uint64_t)n);
}
