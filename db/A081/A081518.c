/*
 * A081518  Final term in row n of A081520.
 * https://oeis.org/A081518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = t-th positive integer m with gcd(m,n) > 1, where t = n-1;
 *            such m are periodic mod n with k = n - phi(n) per period, so
 *            a(n) = floor((t-1)/k)*n + (r-th such m in [1..n]), r = (t-1) mod
 *            k + 1; a(1) = 1
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A081518_gcd(idx_t x, idx_t y)
{
    while (y) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    idx_t k = 0, m;
    for (m = 1; m <= n; m++)
        if (A081518_gcd(n, m) > 1) k++;
    idx_t t = n - 1;
    idx_t q = (t - 1) / k;
    idx_t r = (t - 1) % k + 1;
    idx_t c = 0, found = n;
    for (m = 1; m <= n; m++) {
        if (A081518_gcd(n, m) > 1) {
            c++;
            if (c == r) { found = m; break; }
        }
    }
    return (seq_t)q * (seq_t)n + (seq_t)found;
}
