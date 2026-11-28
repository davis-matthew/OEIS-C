/*
 * A103800  Indices n such that A019565(n)-2 is prime.
 * https://oeis.org/A103800
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search: a(n) = n-th m >= 1 such that A019565(m) - 2 is prime,
 *            where A019565(m) = Product_{k : bit k of m set} prime(k+1)
 * Range:     u8 n <= 52, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   is_prime_u128, is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"
#include "../utils/is_prime_u128.h"

static const uint32_t A019565_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

/* A019565(m) computed natively in 128 bits (exact for m < 2^25). */
static unsigned __int128 A019565_u128(uint64_t m)
{
    unsigned __int128 result = 1;
    unsigned bit = 0;
    while (m != 0) {
        if (m & 1ULL) {
            result *= (unsigned __int128)A019565_primes[bit];
        }
        m >>= 1;
        ++bit;
    }
    return result;
}

static bool A103800_test(uint64_t m)
{
    unsigned __int128 v = A019565_u128(m);
    if (v < 4) return false;          /* v-2 must be >= 2 */
    v -= 2;
    if ((v >> 64) == 0) return is_prime_u64((uint64_t)v);
    return is_prime_u128(v);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    uint64_t m = 0;
    for (;;) {
        ++m;
        if (A103800_test(m)) {
            ++count;
            if (count == n) return (seq_t)m;
        }
    }
}
