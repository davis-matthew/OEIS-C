/*
 * A364997  Numbers k neither squarefree nor prime power such that
 *          rad(k)*A119288(k) > k but rad(k)*A053669(k) < k.
 * https://oeis.org/A364997
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (searched in increasing order) with omega(k)>=2,
 *            rad(k)<k, rad(k)*A119288(k) > k and rad(k)*A053669(k) < k
 * Range:     u8 n <= 19, u16 n <= 8331, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A364997_test(uint64_t k)
{
    uint64_t m = k, rad = 1, p2 = 0;
    int om = 0;
    for (uint64_t p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            rad *= p;
            om++;
            if (om == 2) p2 = p;
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) {
        rad *= m;
        om++;
        if (om == 2) p2 = m;
    }
    if (om < 2 || rad == k) return 0;
    if (!(rad * p2 > k)) return 0;
    uint64_t q = 2;
    for (;;) {
        int prime = 1;
        for (uint64_t d = 2; d * d <= q; d++)
            if (q % d == 0) { prime = 0; break; }
        if (prime && k % q != 0) break;
        q++;
    }
    return rad * q < k;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, k = 1;
    while (cnt < (uint64_t)n) {
        k++;
        if (A364997_test(k)) cnt++;
    }
    return (seq_t)k;
}
