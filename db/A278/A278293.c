/*
 * A278293  a(n) is the number of prime factors of A278291(n) (with
 *          multiplicity).
 * https://oeis.org/A278293
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = bigomega(A278291(n)), where A278291 lists m with
 *            bigomega(m) = bigomega(m-1); computed by linear search
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A278293_omega(idx_t m)
{
    unsigned c = 0;
    while ((m & 1) == 0) { m >>= 1; ++c; }
    for (idx_t p = 3; p <= m / p; p += 2) {
        while (m % p == 0) { m /= p; ++c; }
    }
    if (m > 1) ++c;
    return c;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t found = 0;
    unsigned prev = 1; /* bigomega(2) */
    for (idx_t m = 3; ; ++m) {
        unsigned cur = A278293_omega(m);
        if (cur == prev) {
            ++found;
            if (found == n) return (seq_t)cur;
        }
        prev = cur;
    }
}
