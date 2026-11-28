/*
 * A110500  n-th root of row sums in A093844.
 * https://oeis.org/A110500
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least m >= 2 with m^n == n (mod n*(n-1)/2), i.e.
 *            A093845(n)^(1/n); found by search over m
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static uint64_t A110500_powmod(uint64_t base, uint64_t exp, uint64_t mod)
{
    if (mod == 1) return 0;
    uint64_t r = 1 % mod;
    base %= mod;
    while (exp)
    {
        if (exp & 1) r = (uint64_t)((unsigned __int128)r * base % mod);
        base = (uint64_t)((unsigned __int128)base * base % mod);
        exp >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    /* Row sum = n + d*n(n-1)/2 with d >= 1 must equal m^n; m^n > n requires m >= 2. */
    uint64_t M = (uint64_t)n * (uint64_t)(n - 1) / 2;
    uint64_t target = (uint64_t)n % M;
    for (uint64_t m = 2; ; ++m)
    {
        if (A110500_powmod(m, (uint64_t)n, M) == target)
            return (seq_t)m;
    }
}
