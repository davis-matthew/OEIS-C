/*
 * A351253  a(n) = A276085(A351251(n)).
 * https://oeis.org/A351253
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A276085(A351251(n)); with primorial-base digits d_k of n
 *            and weights w_k = prod_{i<k} prime(i+1), a(n) = Sum_k (d_k -
 *            min(d_k, v_{prime(k+1)}(n))) * w_k, a(0) = 0
 * Range:     u8 n <= 255, u16 n <= 30030, u32 n <= 30030, u64 n <= 30030,
 *            u128 n <= 30030, big any n
 * Validated: full, pass, 30031 terms through n = 30030 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const uint64_t primes[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    uint64_t N = (uint64_t)n;
    if (N == 0) return (seq_t)0;

    uint64_t res = 0;
    uint64_t w = 1;
    for (int k = 0; k < 16; ++k) {
        if (w > N) break;
        uint64_t p = primes[k];
        uint64_t d = (N / w) % p;
        uint64_t v = 0;
        uint64_t m = N;
        while (m % p == 0) { m /= p; ++v; }
        uint64_t e = (d > v) ? d - v : 0;
        res += e * w;
        if (w > UINT64_MAX / p) break;
        w *= p;
    }
    return (seq_t)res;
}
