/*
 * A338797  Triangle read by rows: T(n,k) is the least m such that there exist
 *          positive integers x, y and z satisfying x/n + y/k = z/m where all
 *          fractions are reduced; 1 <= k <= n.
 * https://oeis.org/A338797
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = least reduced denominator of x/n + y/k over x, y prime
 *            to n, k (adding integers does not change it, so x < n, y < k)
 * Range:     u8 n <= 151, u16 n <= 10011, u32 n <= 10011, u64 n <= 10011,
 *            u128 n <= 10011, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A338797_gcd(uint64_t a, uint64_t b) { while (b) { uint64_t t = a % b; a = b; b = t; } return a; }

/* (The old code was wrong from a(72) = T(12,6) = 4 on.) */
seq_t a(idx_t idx)
{
    uint64_t i = (uint64_t)idx, n = 1, k, x, y, best = 0;
    if (i < 1) return (seq_t)0;
    while (n * (n + 1) / 2 < i) n++;
    k = i - (n - 1) * n / 2;
    for (x = 1; x <= n; x++) {
        if (A338797_gcd(x, n) != 1) continue;
        for (y = 1; y <= k; y++) {
            uint64_t num, den, g;
            if (A338797_gcd(y, k) != 1) continue;
            num = x * k + y * n; den = n * k;      /* x/n + y/k */
            g = A338797_gcd(num, den);
            den /= g;
            if (best == 0 || den < best) best = den;
        }
    }
    return (seq_t)best;
}
