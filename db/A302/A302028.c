/*
 * A302028  Permutation of nonnegative integers: a(0) = 0; for n >= 1, a(n) =
 *          1+A057889(A057889(n)-1), where A057889 is a bijective bit-reverse.
 * https://oeis.org/A302028
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 0; for n >= 1, a(n) = 1 + A057889(A057889(n) - 1), where
 *            A057889 reverses the binary digits of the odd part of n and
 *            keeps the trailing zeros
 * Range:     u8 n <= 255, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A057889_rev(seq_t x)
{
    if (x == 0) return 0;
    unsigned tz = 0;
    while ((x & 1) == 0) {
        x >>= 1;
        ++tz;
    }
    seq_t rev = 0;
    while (x != 0) {
        rev = (rev << 1) | (x & 1);
        x >>= 1;
    }
    return rev << tz;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t r = A057889_rev((seq_t)n);
    r = r - 1;
    r = A057889_rev(r);
    return r + 1;
}
