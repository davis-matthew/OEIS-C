/*
 * A082694  Partial sums of A082693.
 * https://oeis.org/A082694
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = Sum_{k=0..n} A082693(k); A082693(m) = 2^(r - min(j,
 *            2r-j)), r = floor(sqrt(m)), j = m - r^2. Full row k sums to
 *            2^(k+2)-3, so a(n) = 4*(2^r-1) - 3r + (partial sum of row r up
 *            to j)
 * Range:     u8 n <= 35, u16 n <= 195, u32 n <= 899, u64 n <= 3843,
 *            u128 n <= 15875, big any n
 * Validated: full, pass, 20164 terms through n = 20163 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A082694_pow2(idx_t e)
{
    seq_t v = 1;
    for (idx_t i = 0; i < e; ++i)
        v = v * 2;
    return v;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 1) <= n)
        ++r;
    idx_t J = n - r * r;

    seq_t total = (seq_t)4 * (A082694_pow2(r) - 1) - (seq_t)3 * (seq_t)r;

    /* partial row sum, j = 0..J */
    seq_t term = A082694_pow2(r); /* value at j = 0 */
    for (idx_t j = 0; j <= J; ++j) {
        if (j > 0) {
            if (j <= r)
                term = term / 2;
            else
                term = term * 2;
        }
        total += term;
    }
    return total;
}
