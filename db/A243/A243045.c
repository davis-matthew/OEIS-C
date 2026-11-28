/*
 * A243045  Largest number k such that k*n/(k+n) and k*n/(k-n) are integers or
 *          0 if no such number exists.
 * https://oeis.org/A243045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   with g = gcd(k,n), k = g*a, n = g*b: both quotients are integers iff
 *            (a+b) | g and |a-b| | g; so k = m*a for b | n, m = n/b, s = a+b | m,
 *            lcm(s, |a-b|) | m, gcd(a,b) = 1, a >= 1, a != b; a(n) = max k, 0 if none
 * Range:     u8 n <= 39, u16 n <= 1299, u32 n <= 10080, u64 n <= 10080,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10080 terms through n = 10080 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t g_gcd(uint64_t x, uint64_t y) { while (y) { uint64_t t = x % y; x = y; y = t; } return x; }

/* k*n/(k+n) = g*a*b/(a+b) with gcd(ab, a+b) = 1, so (a+b) | g; likewise
   k*n/(k-n) = g*a*b/(a-b) needs |a-b| | g (k != n).  Here g = n/b. */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, best = 0;
    for (uint64_t b = 1; b <= N; b++) {
        if (N % b) continue;
        uint64_t m = N / b;
        for (uint64_t s = b + 1; s <= m; s++) {          /* s = a + b, a >= 1 */
            if (m % s) continue;
            uint64_t a = s - b, d = a > b ? a - b : b - a;
            if (d == 0 || m % d || g_gcd(a, b) != 1) continue;
            uint64_t l = s / g_gcd(s, d) * d;
            if (m % l) continue;
            if (m * a > best) best = m * a;
        }
    }
    return (seq_t)best;
}
