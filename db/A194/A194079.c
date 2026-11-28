/*
 * A194079  Number of digits of A014980(n) in decimal representation.
 * https://oeis.org/A194079
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A055642(A014980(n)) = floor(log10(A014980(n))) + 1, where
 *            A014980(0) = 5, A014980(k+1) =
 *            floor(A014980(k)/2)*ceil(A014980(k)/2). The code computes
 *            exactly while the value is small, then iterates the base-10
 *            logarithm: L(k+1) = 2*L(k) - log10(4)
 * Range:     u8 n <= 11, u16 n <= 19, u32 n <= 29, u64 n <= 29, u128 n <= 29,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 29 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    uint64_t x = 5;
    idx_t k = 0;
    while (k < n && x < 4294967296ULL) {
        x = (x / 2) * ((x + 1) / 2);
        k++;
    }
    if (k == n) {
        seq_t d = 1;
        while (x >= 10) {
            x /= 10;
            d++;
        }
        return d;
    }
    long double L = log10l((long double)x);
    const long double LOG10_4 = 0.60205999132796239042747778944898605L;
    for (; k < n; k++)
        L = 2.0L * L - LOG10_4;
    long long fl = (long long)floorl(L);
    return (seq_t)fl + 1;
}
