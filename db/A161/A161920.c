/*
 * A161920  a(n) = A161511(A004760(n)).
 * https://oeis.org/A161920
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A161511(A004760(n+1)), where A004760(n+1) = (n-1) +
 *            2^ceiling(log_2(n)), and A161511(m) = number of 1...0 pairs in
 *            binary of 2m (computed directly by counting zeros to the right
 *            of each 1)
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned c = 0;
    while (c < 63 && (((idx_t)1 << c) < n)) c++;
    idx_t m = (n - 1) + ((idx_t)1 << c);
    idx_t x = m << 1;
    seq_t total = 0;
    idx_t z = 0;
    while (x) {
        if (x & 1) total += (seq_t)z;
        else z++;
        x >>= 1;
    }
    return total;
}
