/*
 * A127108  Triangle read by rows, A127099 * A000012.
 * https://oeis.org/A127108
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = Sum_{c=k..r} T(r,c), T(r,c) = c*sigma(r/c) if c | r else
 *            0 (A127099, rows r>=1), i.e. suffix sums of row r; n = r(r-1)/2
 *            + k - 1
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A127108_sigma(uint64_t m)
{
    seq_t s = 0;
    for (uint64_t i = 1; i <= m / i; ++i) {
        if (m % i == 0) {
            s += (seq_t)i;
            uint64_t j = m / i;
            if (j != i) s += (seq_t)j;
        }
    }
    return s;
}

seq_t a(idx_t n)
{
    uint64_t r = 1;
    uint64_t start = 0; /* index of first entry of row r */
    while (start + r <= (uint64_t)n) {
        start += r;
        ++r;
    }
    uint64_t c0 = (uint64_t)n - start + 1;
    seq_t total = 0;
    for (uint64_t c = c0; c <= r; ++c) {
        if (r % c == 0) {
            total += (seq_t)c * A127108_sigma(r / c);
        }
    }
    return total;
}
