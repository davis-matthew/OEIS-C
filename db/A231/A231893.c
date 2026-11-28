/*
 * A231893  Erroneous version of A000231.
 * https://oeis.org/A231893
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A000231(n) = 2^(2^n-n) + (2^n-1)*2^(2^(n-1)-n) for n >=
 *            1, except a(4) = 4436 (the erroneous printed value; A000231(4) =
 *            4336)
 * Range:     i8 n <= 3, i16 n <= 4, i32 n <= 5, i64 n <= 5, i128 n <= 5,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000231_a(idx_t n)
{
    seq_t one = 1;
    if (n == 0)
        return (seq_t)2;
    uint64_t N = (uint64_t)1 << n;
    uint64_t e1 = N - n;
    uint64_t e2 = (N >> 1) - n;
    seq_t t1 = one << e1;
    seq_t t2 = ((one << n) - 1) * (one << e2);
    return t1 + t2;
}

seq_t a(idx_t n)
{
    if (n == 4)
        return (seq_t)4436;
    return A000231_a(n);
}
