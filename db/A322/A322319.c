/*
 * A322319  a(n) = lcm(A003557(n), A048250(n)).
 * https://oeis.org/A322319
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = lcm(A003557(n), A048250(n)), where A003557(n) = n/rad(n)
 *            and A048250(n) = Product_{p|n} (p+1)
 * Range:     u8 n <= 137, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A322319_gcd(seq_t x, seq_t y) {
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    seq_t u = 1;   /* A003557 */
    seq_t s = 1;   /* A048250 */

    for (uint64_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            for (uint64_t i = 1; i < e; i++)
                u *= (seq_t)p;
            s *= ((seq_t)p + 1);
        }
    }
    if (m > 1)
        s *= ((seq_t)m + 1);

    seq_t g = A322319_gcd(u, s);
    return (u / g) * s;
}
