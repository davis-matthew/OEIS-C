/*
 * A164364  a(n) = A164349(2^n).
 * https://oeis.org/A164364
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A164349(2^n); a(0)=1, a(n) = A164349(2^(n-1) - 1) for
 *            n>=1, evaluated by tracking the index as 2^k - c
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    /* index i = 2^k - c at level k, starting at k = n-1, c = 1 */
    idx_t k = n - 1;
    uint64_t c = 1;

    /* for large k, 2^{k-1} >= c+1 always, so subtraction always occurs:
       2^k - c - (2^{k-1}+1) = 2^{k-1} - (c+1) */
    while (k > 40) {
        c++;
        k--;
    }

    uint64_t i = ((uint64_t)1 << k) - c;
    for (idx_t kk = k; kk > 0; --kk) {
        uint64_t lenPrev = ((uint64_t)1 << (kk - 1)) + 1;
        if (i >= lenPrev)
            i -= lenPrev;
    }
    return (seq_t)i;
}
