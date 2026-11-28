/*
 * A049817  a(n) = Sum_{k=1..n} T(n,k), array T as in A049816.
 * https://oeis.org/A049817
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} T(n,k), where T(n,k) is the number of
 *            nonzero remainders in the Euclidean algorithm applied to n and k
 *            (computed directly by running Euclid for each k)
 * Range:     u8 n <= 82, u16 n <= 9160, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A049817_count(idx_t a, idx_t b)
{
    idx_t cnt = 0;
    while (b != 0) {
        idx_t r = a % b;
        if (r != 0) cnt++;
        a = b;
        b = r;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    idx_t k;
    for (k = 1; k <= n; k++) {
        s += (seq_t)A049817_count(n, k);
    }
    return s;
}
