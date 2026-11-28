/*
 * A177942  Smallest prime divisor of (A177941(n))^2-4.
 * https://oeis.org/A177942
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least prime dividing b(n)^2-4, where b = A177941: b(1)=5,
 *            b(n+1)=b(n)+a(n)-1 (iterative search by trial division)
 * Range:     u8 n <= 13, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A177942_lp(seq_t v)
{
    seq_t l = v - 2, r = v + 2;
    if (l % 2 == 0 || r % 2 == 0) return (seq_t)2;
    for (seq_t i = 3;; i += 2) {
        if (l % i == 0 || r % i == 0) return i;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t val = 5;
    for (idx_t k = 1; k < n; ++k) {
        seq_t p = A177942_lp(val);
        val = val + p - 1;
    }
    return A177942_lp(val);
}
