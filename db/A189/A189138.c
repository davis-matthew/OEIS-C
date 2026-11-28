/*
 * A189138  Zero-one sequence based on the sequence 1+n^2: a(A002522(k))=a(k);
 *          a(A164386(k))=1-a(k), a(1)=0.
 * https://oeis.org/A189138
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; a(k^2+1)=a(k) for k>=1; otherwise n=A164386(m) with
 *            m=n-floor(sqrt(n-1)) and a(n)=1-a(m). Computed iteratively
 * Range:     u8 n <= 135, u16 n <= 135, u32 n <= 135, u64 n <= 135,
 *            u128 n <= 135, big any n
 * Validated: partial, pass, 135 terms through n = 135 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static idx_t A189138_isqrt(idx_t x)
{
    idx_t r = (idx_t)sqrt((double)x);
    while (r > 0 && r > x / r) r--;
    while ((r + 1) <= x / (r + 1)) r++;
    return r;
}

seq_t a(idx_t n)
{
    unsigned flip = 0;
    while (n > 1) {
        idx_t s = A189138_isqrt(n - 1);
        if (s * s == n - 1) {
            n = s;
        } else {
            n -= s;
            flip ^= 1;
        }
    }
    return (seq_t)(1u ^ flip);
}
