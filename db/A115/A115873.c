/*
 * A115873  The least k >= 1 for which A048720(A065621(n),k) = n*k.
 * https://oeis.org/A115873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = least k >= 1 with A048720(A065621(n),k) = n*k (carryless
 *            product of A065621(n) and k equals ordinary n*k); found by
 *            search over k, bounded by A003817(n) < 2n
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 16385, u64 n <= 16385,
 *            u128 n <= 16385, big any n
 * Validated: full, pass, 16385 terms through n = 16385 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A115873_clmul(seq_t x, idx_t j)
{
    seq_t r = 0;
    while (j) {
        if (j & 1) r ^= x;
        x <<= 1;
        j >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t nn = (seq_t)n;
    idx_t low = n & (~n + 1);
    seq_t m = nn ^ (((seq_t)(n - low)) << 1);
    idx_t k;
    for (k = 1; ; k++) {
        seq_t lhs = A115873_clmul(m, k);
        seq_t rhs = nn * (seq_t)k;
        if (lhs == rhs) return (seq_t)k;
    }
}
