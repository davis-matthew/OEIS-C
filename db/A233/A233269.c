/*
 * A233269  a(n) = A055881(A001109(n)).
 * https://oeis.org/A233269
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A055881(A001109(n)); A001109(n) = 6*A001109(n-1) -
 *            A001109(n-2), A001109(0)=0, A001109(1)=1. Computed mod 20! with
 *            the recurrence, then the largest m with m! dividing it is found
 * Range:     u8 n <= 6911, u16 n <= 6911, u32 n <= 6911, u64 n <= 6911,
 *            u128 n <= 6911, big any n
 * Validated: full, pass, 6911 terms through n = 6911 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    /* 20! = 2432902008176640000 */
    const uint64_t M = 2432902008176640000ULL;
    uint64_t p2 = 0, p1 = 1, cur = 1;
    idx_t i;
    for (i = 2; i <= n; i++) {
        cur = (6 * p1 + M - p2) % M;
        p2 = p1;
        p1 = cur;
    }
    uint64_t s = (n == 0) ? 0 : (n == 1 ? 1 : cur);
    uint64_t f = 1;
    unsigned m = 1;
    unsigned res = 0;
    while (m <= 20) {
        f *= m;
        if (s % f == 0) res = m;
        else break;
        m++;
    }
    return (seq_t)res;
}
