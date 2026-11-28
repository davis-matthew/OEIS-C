/*
 * A199218  Prime XOR couples of A199217.
 * https://oeis.org/A199218
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = p XOR (2^i - 2), where p is the n-th term of A199217 (a
 *            prime in 2^i+1..3*2^(i-1)) and the result q is prime in
 *            3*2^(i-1)..2^(i+1)-1; computed by search over successive
 *            intervals
 * Range:     u8 n <= 14, u16 n <= 861, u32 n <= 1500, u64 n <= 1500,
 *            u128 n <= 1500, big any n
 * Validated: full, pass, 1500 terms through n = 1500 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    idx_t count = 0;

    for (unsigned i = 1; i < 63; ++i) {
        uint64_t pow_i = 1ULL << i;
        uint64_t L      = pow_i + 1ULL;
        uint64_t R      = 3ULL * (pow_i >> 1);
        uint64_t mask   = pow_i - 2ULL;
        uint64_t q_low  = R;
        uint64_t q_high = (pow_i << 1) - 1ULL;

        for (uint64_t p = L; p <= R; ++p) {
            if (!is_prime((idx_t)p)) continue;

            uint64_t q = p ^ mask;
            if (q < q_low || q > q_high) continue;
            if (!is_prime((idx_t)q)) continue;

            ++count;
            if (count == n) return (seq_t)q;
        }
    }
    return (seq_t)0;
}
