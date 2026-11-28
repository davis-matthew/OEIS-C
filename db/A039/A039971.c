/*
 * A039971  An example of a d-perfect sequence.
 * https://oeis.org/A039971
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = binomial(n-1, floor((n-1)/2)) mod 3, computed with Lucas'
 *            theorem in base 3
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const int C[3][3] = { {1, 0, 0}, {1, 1, 0}, {1, 2, 1} };
    uint64_t N = (uint64_t)n - 1;
    uint64_t K = N / 2;
    int r = 1;
    while (N > 0 || K > 0) {
        int ni = (int)(N % 3);
        int ki = (int)(K % 3);
        r = (r * C[ni][ki]) % 3;
        if (r == 0) break;
        N /= 3;
        K /= 3;
    }
    return (seq_t)r;
}
