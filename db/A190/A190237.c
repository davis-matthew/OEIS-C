/*
 * A190237  Positions of 0 in A190236; complement of A190238.
 * https://oeis.org/A190237
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190236(k) = 0, where A190236(k) =
 *            ceiling(k/2) + floor(m/2) - floor((k+m)/2) and m =
 *            floor(k*sqrt(5)); found by a linear scan with an incremental
 *            integer square root
 * Range:     u8 n <= 6, u16 n <= 84, u32 n <= 8000, u64 n <= 8000,
 *            u128 n <= 8000, big any n
 * Validated: full, pass, 8000 terms through n = 8000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    seq_t m = 0;
    idx_t count = 0;
    seq_t k = 0;
    for (;;) {
        k++;
        seq_t t = (seq_t)5 * k * k;
        while ((m + 1) * (m + 1) <= t) m++;
        seq_t v = ((k + 1) >> 1) + (m >> 1);
        seq_t w = (k + m) >> 1;
        if (v == w) {
            count++;
            if (count == n) return k;
        }
    }
}
