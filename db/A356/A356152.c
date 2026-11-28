/*
 * A356152  Numerator of n / the smallest positive k such that n divides
 *          k*A276086(k), where A276086 is primorial base exp-function.
 * https://oeis.org/A356152
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac
 * Formula:   a(n) = n / gcd(n, A355944(n)), where A355944(n) is the smallest
 *            k>=1 with n | k*A276086(k); found by linear search over k,
 *            computing A276086(k) mod n from primorial-base digits
 * Range:     u8 n <= 1763, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A356152_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n)
{
    static const uint64_t P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    uint64_t N = (uint64_t)n;
    if (N <= 1) return (seq_t)1;

    uint64_t kk = N;
    for (uint64_t k = 1; k <= N; ++k) {
        uint64_t rem = k;
        uint64_t acc = 1 % N;
        for (int i = 0; i < 16 && rem > 0; ++i) {
            uint64_t d = rem % P[i];
            rem /= P[i];
            uint64_t p = P[i] % N;
            for (uint64_t j = 0; j < d; ++j)
                acc = (uint64_t)(((unsigned __int128)acc * p) % N);
        }
        uint64_t tot = (uint64_t)(((unsigned __int128)(k % N) * acc) % N);
        if (tot == 0) { kk = k; break; }
    }
    uint64_t g = A356152_gcd(N, kk);
    return (seq_t)(N / g);
}
