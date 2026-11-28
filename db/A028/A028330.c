/*
 * A028330  Elements to the right of the central elements of the even-Pascal
 *          triangle A028326.
 * https://oeis.org/A028330
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = 2*binomial(n+1, k+1+floor((n+1)/2)), 0<=k<=floor(n/2),
 *            read by rows; a(n) = 2*A014413(n)
 * Range:     u8 n <= 24, u16 n <= 80, u32 n <= 288, u64 n <= 1121,
 *            u128 n <= 2549, big any n
 * Validated: full, pass, 2550 terms through n = 2549 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t rem = n;
    while (rem >= r / 2 + 1) {
        rem -= r / 2 + 1;
        r++;
    }
    idx_t k = rem;
    return (seq_t)2 * binomial(r + 1, k + 1 + (r + 1) / 2);
}
