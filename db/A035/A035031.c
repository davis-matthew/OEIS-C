/*
 * A035031  For n >= 7, max(A151799(n), 2*A151799(floor((n-1)/2))).
 * https://oeis.org/A035031
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = max(A151799(n), 2*A151799(floor((n-1)/2))) for n >= 7,
 *            where A151799(n) = largest prime < n; a(1)=1, a(2)=2, a(3)=2,
 *            a(4)=3, a(5)=3, a(6)=5
 * Range:     u8 n <= 257, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/is_prime.h"

static idx_t A151799_prev_prime(idx_t n)
{
    idx_t p = n - 1;
    for (;; --p)
    {
        if (is_prime(p)) return p;
    }
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)2;
    if (n < 7)
        return (seq_t)A151799_prev_prime(n);
    seq_t x = (seq_t)A151799_prev_prime(n);
    seq_t y = (seq_t)2 * (seq_t)A151799_prev_prime((n - 1) / 2);
    return x > y ? x : y;
}
