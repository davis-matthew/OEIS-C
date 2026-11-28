/*
 * A379501  a(n) = (3/2)*A019565((2n-1)^2) - A019565(A001065((2n-1)^2)), where
 *          A019565 is the base-2 exp-function, and A001065 is the sum of
 *          proper divisors of n.
 * https://oeis.org/A379501
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = 3*A019565(m-1) - A019565(A001065(m)), m = (2n-1)^2 (m is odd, so
 *            A019565(m)/2 = A019565(m-1)); products and a difference, exact mod 2^w
 * Range:     i8 n <= 2, i16 n <= 5, i32 n <= 37, i64 n <= 313,
 *            i128 n <= 15797, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint32_t A379501_pr[64] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263, 269, 271, 277, 281, 283, 293, 307, 311
};

static seq_t A379501_e(uint64_t n)
{
    seq_t r = 1;
    for (unsigned b = 0; n; n >>= 1, b++) if (n & 1) r *= (seq_t)A379501_pr[b];
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (2 * (uint64_t)n - 1) * (2 * (uint64_t)n - 1), s = 0;
    for (uint64_t i = 1; i * i <= m; i++)
        if (m % i == 0) { if (i < m) s += i; uint64_t c = m / i; if (c < m && c != i) s += c; }
    return (seq_t)3 * A379501_e(m - 1) - A379501_e(s);
}
