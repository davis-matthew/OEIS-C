/*
 * A066093  Duplicate of A022342.
 * https://oeis.org/A066093
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = floor((n+1)*phi) - 1, phi = (1+sqrt(5))/2; i.e.
 *            A022342(n+1)
 * Range:     i8 n <= 5, i16 n <= 24, i32 n <= 24, i64 n <= 24, i128 n <= 24,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 24 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A066093_isqrt5(seq_t N)
{
    /* floor(sqrt(5*N*N)), known to lie in [2N, 3N] */
    seq_t target = (seq_t)5 * N * N;
    seq_t low = 2 * N;
    seq_t high = 3 * N;
    while (low < high)
    {
        seq_t mid = low + (high - low + 1) / 2;
        if (mid * mid <= target)
            low = mid;
        else
            high = mid - 1;
    }
    return low;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n + 1;
    seq_t s = A066093_isqrt5(N);
    return (N + s) / 2 - 1;
}
