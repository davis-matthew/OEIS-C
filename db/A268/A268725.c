/*
 * A268725  Square array A(i,j) = A003188(A006068(i) * A006068(j)), read by
 *          antidiagonals as A(1,1), A(1,2), A(2,1), A(1,3), A(2,2), A(3,1),
 *          ...
 * https://oeis.org/A268725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(i,j) = A003188(A006068(i) * A006068(j)), read by
 *            antidiagonals; A003188(m) = m XOR floor(m/2); A006068(m) = m XOR
 *            floor(m/2) XOR floor(m/4) XOR
 * Range:     u8 n <= 260, u16 n <= 15051, u32 n <= 15051, u64 n <= 15051,
 *            u128 n <= 15051, big any n
 * Validated: full, pass, 15051 terms through n = 15051 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A003188_a(seq_t m)
{
    return m ^ (m >> 1);
}

static seq_t A006068_a(seq_t m)
{
    seq_t result = m;
    seq_t shifted = m;
    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }
    return result;
}

seq_t a(idx_t n)
{
    /* find d with d(d-1)/2 < n <= d(d+1)/2 */
    idx_t d = (idx_t)((sqrt(8.0 * (double)n) + 1.0) / 2.0);
    if (d < 1) d = 1;
    while (d > 1 && d * (d - 1) / 2 >= n) d--;
    while (d * (d + 1) / 2 < n) d++;
    idx_t k = n - d * (d - 1) / 2;
    idx_t i = k;
    idx_t j = d + 1 - k;
    seq_t gi = A006068_a((seq_t)i);
    seq_t gj = A006068_a((seq_t)j);
    return A003188_a(gi * gj);
}
