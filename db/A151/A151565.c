/*
 * A151565  Duplicate of A060632.
 * https://oeis.org/A151565
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 2^wt(floor((n-1)/2)), i.e. A060632(n-1)
 * Range:     i8 n <= 34, i16 n <= 34, i32 n <= 34, i64 n <= 34, i128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A060632_a(idx_t n)
{
    uint64_t tmp = n >> 1;
    unsigned int pc = 0;
    while (tmp) {
        tmp &= tmp - 1;
        pc++;
    }
    seq_t result = (seq_t)1;
    result <<= pc;
    return result;
}

seq_t a(idx_t n)
{
    return A060632_a(n - 1);
}
