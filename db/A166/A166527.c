/*
 * A166527  Complement of A076537.
 * https://oeis.org/A166527
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) is the n-th smallest c(p,q) = (p+q-2)*(p+q-1)/2 + p
 *            with gcd(p,q) = 1, enumerating diagonals s = p+q in increasing
 *            order
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A166527_gcd(uint64_t x, uint64_t y)
{
    while (y != 0) {
        uint64_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    for (idx_t s = 2; ; ++s) {
        for (idx_t p = 1; p < s; ++p) {
            idx_t q = s - p;
            if (A166527_gcd((uint64_t)p, (uint64_t)q) == 1) {
                ++count;
                if (count == n) {
                    seq_t t = ((seq_t)(s - 2) * (seq_t)(s - 1)) / (seq_t)2;
                    return t + (seq_t)p;
                }
            }
        }
    }
}
