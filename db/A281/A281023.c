/*
 * A281023  Partial sums of A067392.
 * https://oeis.org/A281023
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{i=1..n} A067392(i), A067392(i) = i*(i+1)/2 -
 *            i*phi(i)/2 for i >= 2, A067392(1) = 0
 * Range:     u8 n <= 14, u16 n <= 98, u32 n <= 4034, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

static seq_t A067392_a(idx_t n)
{
    if (n <= 1) return 0;
    uint64_t nu = (uint64_t)n;
    seq_t sum = (seq_t)nu * ((seq_t)nu + 1) / 2;
    seq_t sub = (seq_t)nu * (seq_t)totient_u64(nu) / 2;
    return sum - sub;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    for (idx_t i = 2; i <= n; i++) s += A067392_a(i);
    return s;
}
