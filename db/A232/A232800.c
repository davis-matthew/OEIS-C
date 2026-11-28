/*
 * A232800  Denominators written by antidiagonals of interleaved A063524(n)
 *          and A002427(n)/A006955(n).
 * https://oeis.org/A232800
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac, less
 * Formula:   a(n) = denominator of T(d,k) = Sum_{i=0..k}
 *            binomial(k,i)*Br(d-k+i), where n = d(d+1)/2 + k, 0<=k<=d, and
 *            Br(m) = A063524(m/2) for even m, Br(m) =
 *            A002427((m-1)/2)/A006955((m-1)/2) for odd m
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t d = 0;
    while ((d + 1) * (d + 2) / 2 <= N) d++;
    uint64_t k = N - d * (d + 1) / 2;
    uint64_t *C = (uint64_t *)malloc((size_t)(k + 1) * sizeof(uint64_t));
    seq_t r = 1;
    for (uint64_t p = 2; p <= d + 1; p++) {
        if (!is_prime_u64(p)) continue;
        /* binomial row k mod p */
        for (uint64_t i = 0; i <= k; i++) C[i] = 0;
        C[0] = 1 % p;
        for (uint64_t row = 1; row <= k; row++)
            for (uint64_t i = row; i >= 1; i--)
                C[i] = (C[i] + C[i - 1]) % p;
        uint64_t s = 0;
        for (uint64_t i = 0; i <= k; i++) {
            uint64_t m = d - k + i;
            if ((m & 1) && m >= 3 && (m - 1) % (p - 1) == 0 && m % p != 0) {
                uint64_t e = (p - m % p) % p;
                s = (s + C[i] * e) % p;
            }
        }
        if (s != 0) r *= (seq_t)p;
    }
    free(C);
    return r;
}
