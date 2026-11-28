/*
 * A178380  The greatest common prime divisor of n, A000032(n)-1 and
 *          A001608(n), or 1 if no such greatest common divisor exists.
 * https://oeis.org/A178380
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest prime p dividing gcd(n, A000032(n)-1,
 *            A001608(n)), or 1 if that gcd is 1; computed mod n by O(n)
 *            recurrences
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    uint64_t x = 2 % m, y = 1 % m, t;
    uint64_t i;
    /* Lucas L(n) mod m: L(0)=2, L(1)=1 */
    for (i = 1; i < m; i++) {
        t = x + y;
        if (t >= m) t -= m;
        x = y;
        y = t;
    }
    uint64_t L = y;
    /* Perrin P(n) mod m: P(0)=3, P(1)=0, P(2)=2 */
    uint64_t p0 = 3 % m, p1 = 0, p2 = 2 % m;
    for (i = 3; i <= m; i++) {
        t = p0 + p1;
        if (t >= m) t -= m;
        p0 = p1;
        p1 = p2;
        p2 = t;
    }
    uint64_t P = (m == 1) ? 0 : (m == 2 ? p2 : p2);
    uint64_t Lm1 = (L + m - 1) % m;
    /* gcd(m, Lm1, P); gcd(m, 0) = m */
    uint64_t g = m, b;
    b = Lm1;
    while (b) { t = g % b; g = b; b = t; }
    b = P;
    while (b) { t = g % b; g = b; b = t; }
    if (g <= 1) return (seq_t)1;
    uint64_t best = 1, d;
    for (d = 2; d * d <= g; d++) {
        if (g % d == 0) {
            best = d;
            while (g % d == 0) g /= d;
        }
    }
    if (g > 1) best = g;
    return (seq_t)best;
}
