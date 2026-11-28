/*
 * A115237  Matrix square of triangle A003983.
 * https://oeis.org/A115237
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = Sum_{k=c..r} M(r,k)*M(k,c) with M(r,k) = min(k+1,
 *            r-k+1) (triangle A003983); a(n) is the n-th entry of T read by
 *            rows
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A115237_min(uint64_t x, uint64_t y) {
    return (seq_t)(x < y ? x : y);
}

seq_t a(idx_t n) {
    uint64_t r = 0, rem = (uint64_t)n;
    while (rem > r) {
        rem -= r + 1;
        r++;
    }
    uint64_t c = rem;
    seq_t s = 0;
    for (uint64_t k = c; k <= r; k++) {
        seq_t x = A115237_min(k + 1, r - k + 1);
        seq_t y = A115237_min(c + 1, k - c + 1);
        s += x * y;
    }
    return s;
}
