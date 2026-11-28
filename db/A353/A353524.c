/*
 * A353524  A003557 applied to the prime shadow of primorial base
 *          exp-function: a(n) = A003557(A181819(A276086(n))).
 * https://oeis.org/A353524
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A003557(A181819(A276086(n))); the digits of n in
 *            primorial base are the exponents of successive primes, and a(n)
 *            = Product_{e>=1, c_e>=1} prime(e)^(c_e-1), where c_e is the
 *            number of digits equal to e
 * Range:     u8 n <= 10223, u16 n <= 11550, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11551 terms through n = 11550 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static const unsigned pr[64] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
        31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
        73, 79, 83, 89, 97, 101, 103, 107, 109, 113,
        127, 131, 137, 139, 149, 151, 157, 163, 167, 173,
        179, 181, 191, 193, 197, 199, 211, 223, 227, 229,
        233, 239, 241, 251, 257, 263, 269, 271, 277, 281,
        283, 293, 307, 311
    };
    unsigned cnt[64];
    for (int i = 0; i < 64; i++) cnt[i] = 0;

    uint64_t m = (uint64_t)n;
    for (int k = 0; k < 64 && m > 0; k++) {
        uint64_t p = pr[k];
        uint64_t d = m % p;
        m /= p;
        if (d > 0) cnt[d]++;
    }

    seq_t result = 1;
    for (int e = 1; e < 64; e++) {
        for (unsigned j = 1; j < cnt[e]; j++)
            result *= (seq_t)pr[e - 1];
    }
    return result;
}
