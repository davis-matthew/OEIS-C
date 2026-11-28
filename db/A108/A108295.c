/*
 * A108295  Values of 2p-6n-3 associated with A108294.
 * https://oeis.org/A108295
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = 2p-6n-3 where p = A108294(n) is the least prime with
 *            p-6n-3 a power of 2 and 2p-6n-3 prime (search over powers of 2)
 * Range:     u8 n <= 13, u16 n <= 13, u32 n <= 13, u64 n <= 13, u128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    uint64_t n6 = (uint64_t)n * 6ULL;
    uint64_t pw = 1ULL;

    while (true) {
        uint64_t p = pw + n6 + 3ULL;
        if (is_prime_u64(p)) {
            uint64_t q = (p << 1) - n6 - 3ULL;
            if (is_prime_u64(q))
                return (seq_t)q;
        }
        if (pw > (UINT64_MAX >> 2))
            break;
        pw <<= 1;
    }
    return (seq_t)-1;
}
