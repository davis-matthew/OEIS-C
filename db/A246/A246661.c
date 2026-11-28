/*
 * A246661  Run Length Transform of swinging factorials (A056040).
 * https://oeis.org/A246661
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Product over maximal runs of 1's in binary n of
 *            A056040(run length); a(0) = 1
 * Range:     u8 n <= 510, u16 n <= 8191, u32 n <= 8191, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A056040_a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;

    idx_t m = n / 2;
    seq_t res = (seq_t)1;

    for (idx_t k = 1; k <= m; ++k) {
        res = res * (seq_t)(m + k) / (seq_t)k;
    }

    if ((n & 1U) == 0)
        return res;
    else
        return res * (seq_t)n;
}

seq_t a(idx_t n)
{
    seq_t prod = (seq_t)1;
    idx_t i = n;
    idx_t run = 0;

    while (i > 0) {
        if (i & 1U) {
            run++;
        } else {
            if (run != 0) {
                prod *= A056040_a(run);
                run = 0;
            }
        }
        i >>= 1;
    }
    if (run != 0) {
        prod *= A056040_a(run);
    }

    return prod;
}
