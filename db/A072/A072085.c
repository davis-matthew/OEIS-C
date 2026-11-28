/*
 * A072085  a(n) = A072084(A072084(n)).
 * https://oeis.org/A072085
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   a(n) = A072084(A072084(n)), where A072084(n) = Product_{p^e ||
 *            n} popcount(p)^e, A072084(1) = 1
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A072085_inner(uint64_t n)
{
    if (n <= 1) return 1;
    uint64_t result = 1;
    if ((n & 1ULL) == 0) {
        while ((n & 1ULL) == 0) n >>= 1;   /* popcount(2) = 1 */
    }
    for (uint64_t d = 3; d * d <= n; d += 2) {
        if (n % d == 0) {
            uint64_t pop = (uint64_t)__builtin_popcountll(d);
            while (n % d == 0) {
                n /= d;
                result *= pop;
            }
        }
    }
    if (n > 1) result *= (uint64_t)__builtin_popcountll(n);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = A072085_inner((uint64_t)n);
    return (seq_t)A072085_inner(m);
}
