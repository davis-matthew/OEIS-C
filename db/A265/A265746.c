/*
 * A265746  Jacobsthal greedy base (A265747) interpreted as base-3 numbers,
 *          then shown in decimal.
 * https://oeis.org/A265746
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(0) = 0; a(n) = 3^(A130249(n)-2) + a(n - A001045(A130249(n)));
 *            computed by greedy Jacobsthal digits (0..2) read in base 3
 * Range:     u8 n <= 51, u16 n <= 1705, u32 n <= 10923, u64 n <= 10923,
 *            u128 n <= 10923, big any n
 * Validated: full, pass, 10924 terms through n = 10923 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t J[100];
    int k = 1;
    int i;
    uint64_t rem = (uint64_t)n;
    seq_t result = (seq_t)0;

    if (n == 0) return (seq_t)0;

    J[0] = 0;
    J[1] = 1;
    /* build Jacobsthal numbers while they do not exceed n */
    while (k < 99) {
        uint64_t a1 = J[k], a0 = J[k - 1];
        uint64_t nx;
        if (a0 > (UINT64_MAX - a1) / 2) break;
        nx = a1 + 2 * a0;
        if (nx > rem) break;
        J[k + 1] = nx;
        k++;
    }

    for (i = k; i >= 2; i--) {
        uint64_t d = rem / J[i];
        if (d > 2) d = 2;
        rem -= d * J[i];
        result = result * (seq_t)3 + (seq_t)d;
    }
    return result;
}
