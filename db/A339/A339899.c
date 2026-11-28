/*
 * A339899  a(n) = gcd(A019565(2n)-1, A000265(phi(A019565(2n)))).
 * https://oeis.org/A339899
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = gcd(m-1, A000265(phi(m))) where m = A019565(2n) =
 *            Product_{bit j of n set} prime(j+2); phi(m) = Product (p-1) as m
 *            is squarefree
 * Range:     u8 n <= 13, u16 n <= 61, u32 n <= 1014, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

static const uint32_t A339899_primes[65] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311,
    313
};

seq_t a(idx_t n)
{
    seq_t m = 1;
    seq_t odd = 1;
    unsigned j = 0;
    while (n != 0) {
        if (n & 1ULL) {
            uint32_t p = A339899_primes[j + 1];
            uint32_t q = p - 1;
            while ((q & 1u) == 0) q >>= 1;
            m *= (seq_t)p;
            odd *= (seq_t)q;
        }
        n >>= 1;
        ++j;
    }
    return gcd(m - 1, odd);
}
