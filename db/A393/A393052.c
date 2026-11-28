/*
 * A393052  Number of divisors d of n such that d and A276086(d) are not
 *          coprime, where A276086 is the primorial base exp-function.
 * https://oeis.org/A393052
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = #{d | n : gcd(d, A276086(d)) > 1}; prime(j+1) divides A276086(d) iff the j-th
 *            primorial-base digit of d is nonzero, so no product is formed
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const uint64_t A393052_pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

static int A393052_hit(uint64_t d)
{
    uint64_t r = d;
    for (int k = 0; r; k++) {
        uint64_t dg = r % A393052_pr[k];
        r /= A393052_pr[k];
        if (dg && d % A393052_pr[k] == 0) return 1;
    }
    return 0;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, div[20000];
    int c = 1;
    div[0] = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        int c0 = c;
        uint64_t q = 1;
        for (unsigned j = 1; j <= e; j++) { q *= p; for (int i = 0; i < c0; i++) div[c++] = div[i] * q; }
    }
    seq_t res = 0;
    for (int i = 0; i < c; i++) if (A393052_hit(div[i])) res += 1;
    return res;
}
