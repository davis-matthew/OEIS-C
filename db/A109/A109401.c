/*
 * A109401  Number of primes in the first n terms of A109400.
 * https://oeis.org/A109401
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A010051(A109400(m)); block k of A109400
 *            (1..k, then first k primes) contains k + pi(k) primes; the last
 *            block is counted partially
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t k = 1;
    uint64_t pik = 0;
    seq_t total = 0;
    for (;;) {
        if (is_prime((idx_t)k)) pik++;
        if ((unsigned __int128)k * (k + 1) >= (unsigned __int128)n) break;
        total += (seq_t)k + (seq_t)pik;
        k++;
    }
    uint64_t m = (uint64_t)n - (k - 1) * k; /* position in block k, 1..2k */
    if (m <= k) {
        for (uint64_t j = 2; j <= m; ++j)
            if (is_prime((idx_t)j)) total += 1;
    } else {
        total += (seq_t)pik + (seq_t)(m - k);
    }
    return total;
}
