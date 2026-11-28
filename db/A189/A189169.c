/*
 * A189169  Zero-one sequence based on the sequence n(n+2):
 *          a(A005563(k))=a(k); a(A183299(k))=1-a(k), a(1)=1, a(2)=0.
 * https://oeis.org/A189169
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1, a(2)=0; a(k(k+2)) = a(k); for n not of the form k(k+2),
 *            n is the j-th such number (j>=3) and a(n) = 1 - a(j)
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 97 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

seq_t a(idx_t n) {
    int flip = 0;
    while (n > 2) {
        idx_t s = isqrt(n + 1);
        if (s * s == n + 1) {
            n = s - 1;
        } else {
            n = n - (s - 1);
            flip ^= 1;
        }
    }
    int v = (n == 1) ? 1 : 0;
    v ^= flip;
    return (seq_t)v;
}
