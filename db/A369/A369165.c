/*
 * A369165  a(n) = A001222(A000688(n)).
 * https://oeis.org/A369165
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   additive with a(p^e) = A001222(A000041(e)): the number of prime
 *            factors, with multiplicity, of the partition number p(e)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code tabulated a(p^e) only for small e (a(128) needs p(7) = 15 =
   3*5, so 2). p(e) is formed exactly (e < 64 for 64-bit n, p(63) =
   1505499) and factored by trial division. */
static unsigned A369165_bigomega_partition(uint64_t e)
{
    uint64_t P[64] = {1}, x, d;
    unsigned c = 0, i, k;
    for (i = 1; i <= e; i++) {              /* p(i) by Euler's pentagonal recurrence */
        long long s = 0;
        for (k = 1;; k++) {
            long long g1 = (long long)k * (3 * k - 1) / 2, g2 = (long long)k * (3 * k + 1) / 2;
            int sg = (k & 1) ? 1 : -1;
            if (g1 > (long long)i) break;
            s += sg * (long long)P[i - g1];
            if (g2 <= (long long)i) s += sg * (long long)P[i - g2];
        }
        P[i] = (uint64_t)s;
    }
    x = P[e];
    for (d = 2; d * d <= x; d++)
        while (x % d == 0) { x /= d; c++; }
    if (x > 1) c++;
    return c;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, P;
    seq_t r = 0;
    for (P = 2; P * P <= m; P++) {
        uint64_t e = 0;
        while (m % P == 0) { m /= P; e++; }
        if (e) r += (seq_t)A369165_bigomega_partition(e);
    }
    if (m > 1) r += (seq_t)A369165_bigomega_partition(1);
    return r;
}
