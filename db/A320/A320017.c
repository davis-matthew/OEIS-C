/*
 * A320017  a(1) = 1; for n > 1, a(n) = Product_{d|n} A019565(d)^[moebius(d) =
 *          +1].
 * https://oeis.org/A320017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1; for n > 1, a(n) = Product_{d|n, mu(d)=1} A019565(d),
 *            where A019565(d) = Product_{k in bits of d} prime(k+1)
 * Range:     u8 n <= 14, u16 n <= 29, u32 n <= 185, u64 n <= 509,
 *            u128 n <= 2309, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/factor_u64.h"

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

static seq_t A019565_a(uint64_t n)
{
    seq_t result = 1;
    unsigned bit = 0;
    while (n != 0) {
        if (n & 1ULL) result *= (seq_t)A019565_primes[bit];
        n >>= 1;
        ++bit;
    }
    return result;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;

    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    seq_t res = 1;
    unsigned total = 1U << (unsigned)cnt;
    for (unsigned mask = 0; mask < total; ++mask) {
        uint64_t d = 1;
        unsigned parity = 0;
        for (unsigned i = 0; i < (unsigned)cnt; ++i) {
            if (mask & (1U << i)) {
                d *= pr[i];
                parity ^= 1;
            }
        }
        if (parity == 0) res *= A019565_a(d);
    }
    return res;
}
