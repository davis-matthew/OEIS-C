/*
 * A048276  a(n) = number of squarefree numbers among C(n,k), k=0..n.
 * https://oeis.org/A048276
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k = 0..n : C(n,k) squarefree}; by Kummer v_p(C(n,k)) is
 *            the number of carries adding k and n-k in base p, and only p <=
 *            sqrt(n) can give two
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-24)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The old code rebuilt tables of v_p(m!) for every prime p <= n on each new
   n without freeing the old ones (out of memory, SIGSEGV at n = 2759). */
static int A048276_carry_le1(uint64_t x, uint64_t y, uint64_t p)
{
    int c = 0, carry = 0;
    while (x || y) {
        uint64_t s = x % p + y % p + (uint64_t)carry;
        carry = s >= p;
        c += carry;
        if (c > 1) return 0;
        x /= p; y /= p;
    }
    return 1;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, k, p;
    static uint64_t pr[4096];
    int np = 0, i;
    seq_t count = 0;
    for (p = 2; p * p <= N; p++) {          /* primes <= sqrt(n) */
        uint64_t d;
        for (d = 2; d * d <= p && p % d; d++) ;
        if (d * d > p) {
            if (np == 4096) break;          /* covers n < 38873^2, about 1.5e9 */
            pr[np++] = p;
        }
    }
    for (k = 0; k <= N; k++) {
        for (i = 0; i < np; i++)
            if (!A048276_carry_le1(k, N - k, pr[i])) break;
        if (i == np) count++;
    }
    return count;
}
