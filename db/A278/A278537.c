/*
 * A278537  a(n) = index of the column where n is located in array A278511,
 *          a(1) = 0.
 * https://oeis.org/A278537
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=0; a(2n)=n; for odd n, a(n)=1 if n is in A000960 (Flavius
 *            sieve survivor), else 1 + A278529(n), where A278529(n) is the
 *            position of n in the round that removes it
 * Range:     u8 n <= 511, u16 n <= 10707, u32 n <= 10707, u64 n <= 10707,
 *            u128 n <= 10707, big any n
 * Validated: full, pass, 10707 terms through n = 10707 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A278537_flavius_round(idx_t n)
{
    idx_t pos = n;
    for (idx_t step = 2; step <= pos; ++step) {
        if (pos % step == 0)
            return (seq_t)(pos / step);
        pos -= pos / step;
    }
    return (seq_t)0;
}

seq_t a(idx_t n)
{
    if (n <= 1)
        return (seq_t)0;
    if ((n & 1) == 0)
        return (seq_t)(n / 2);
    seq_t r = A278537_flavius_round(n);
    if (r == 0)
        return (seq_t)1;
    return r + 1;
}
