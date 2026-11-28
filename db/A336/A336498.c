/*
 * A336498  Irregular triangle read by rows where T(n,k) is the number of
 *          divisors of n! with k prime factors, counted with multiplicity.
 * https://oeis.org/A336498
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = coefficient of x^k in prod_{p<=m} (1+x+...+x^e_p), e_p =
 *            Legendre exponent of p in m!, where (m,k) is the position of n
 *            in the triangle rows (row m has Omega(m!)+1 entries)
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 76 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static int A336498_omega_small(idx_t x)
{
    int c = 0;
    for (idx_t p = 2; p * p <= x; p++) {
        while (x % p == 0) { x /= p; c++; }
    }
    if (x > 1) c++;
    return c;
}

seq_t a(idx_t n)
{
    idx_t row = 0;
    idx_t rem = n;
    idx_t om = 0; /* Omega(row!) */
    for (;;) {
        if (row >= 2) om += (idx_t)A336498_omega_small(row);
        idx_t len = om + 1;
        if (rem < len) break;
        rem -= len;
        row++;
    }
    size_t L = (size_t)om + 1;
    seq_t *dp = mem_new(seq_t, L);
    dp[0] = 1;
    size_t deg = 0;
    for (idx_t p = 2; p <= row; p++) {
        int prime = 1;
        for (idx_t d = 2; d * d <= p; d++) if (p % d == 0) { prime = 0; break; }
        if (!prime) continue;
        size_t e = 0;
        for (idx_t q = p; q <= row; q *= p) e += (size_t)(row / q);
        size_t nd = deg + e;
        for (size_t i = nd + 1; i-- > 0; ) {
            seq_t s = 0;
            for (size_t j = 0; j <= e && j <= i; j++) {
                if (i - j <= deg) s += dp[i - j];
            }
            dp[i] = s;
        }
        deg = nd;
    }
    seq_t res = dp[(size_t)rem];
    mem_free(dp);
    return res;
}
