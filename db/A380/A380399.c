/*
 * A380399  The number of nonunitary divisors of n that are perfect powers
 *          (A001597).
 * https://oeis.org/A380399
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = #{d | n : d > 1, gcd(d, n/d) > 1, d a perfect power}; with d = Prod p^f_p this is
 *            some 0 < f_p < e_p and gcd of the nonzero f_p > 1 (counted over exponent vectors)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A380399_e[64];
static int A380399_c;

static unsigned A380399_g(unsigned x, unsigned y) { while (y) { unsigned t = x % y; x = y; y = t; } return x; }

static seq_t A380399_dfs(int i, unsigned g, int nonu)
{
    if (i == A380399_c) return (g > 1 && nonu) ? 1 : 0;
    seq_t r = 0;
    for (unsigned f = 0; f <= A380399_e[i]; f++)
        r += A380399_dfs(i + 1, f ? A380399_g(g, f) : g, nonu || (f > 0 && f < A380399_e[i]));
    return r;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    A380399_c = 0;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        A380399_e[A380399_c++] = e;
    }
    return A380399_dfs(0, 0, 0);
}
