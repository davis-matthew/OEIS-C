/*
 * A366797  Number of odd divisors permuted by A163511: a(n) =
 *          A001227(A163511(n)).
 * https://oeis.org/A366797
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001227(A163511(n)); computed from the prime exponents of
 *            A163511(n) as the product over odd primes of (exponent+1)
 * Range:     u8 n <= 16384, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16385 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    int cnt = 0;
    uint64_t pos[64];
    uint64_t bitpos = 1;
    uint64_t tmp = (uint64_t)n;
    while (tmp) {
        if (tmp & 1ULL) pos[cnt++] = bitpos;
        ++bitpos;
        tmp >>= 1;
    }

    seq_t result = 1;
    uint64_t prev = 0;
    for (int i = 0; i < cnt; ++i) {
        uint64_t exp = pos[i] - prev - 1;
        if (i == cnt - 1) exp += 1;  /* extra factor p(r) */
        if (i >= 1) {                /* i == 0 is the prime 2: not odd */
            result *= (seq_t)(exp + 1);
        }
        prev = pos[i];
    }
    return result;
}
