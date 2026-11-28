/*
 * A220515  Numbers n such that A183054(n) is not equal to A188569(n).
 * https://oeis.org/A220515
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 such that 24k-1 is not squarefree (A183054
 *            differs from A188569 exactly when the order of discriminant
 *            1-24k is non-maximal); computed by a sieve over k
 * Range:     u8 n <= 18, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static long long A_inv24(long long m) {
    /* inverse of 24 modulo m (gcd(24,m)=1), extended Euclid */
    long long r0 = m, r1 = 24 % m, t0 = 0, t1 = 1;
    while (r1) {
        long long q = r0 / r1, t;
        t = r0 - q * r1; r0 = r1; r1 = t;
        t = t0 - q * t1; t0 = t1; t1 = t;
    }
    t0 %= m;
    if (t0 < 0) t0 += m;
    return t0;
}

seq_t a(idx_t n) {
    long long target = (long long)n;
    long long L = target * 12 + 100;
    for (;;) {
        unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
        if (!mark) return 0;
        for (long long p = 5; (24 * L - 1) / p >= p; p += 2) {
            if (p % 3 == 0) continue;
            long long m = p * p;
            long long k0 = A_inv24(m);
            if (k0 == 0) k0 = m;
            for (long long k = k0; k <= L; k += m) mark[k] = 1;
        }
        long long cnt = 0;
        for (long long k = 1; k <= L; ++k) {
            if (mark[k]) {
                if (++cnt == target) {
                    free(mark);
                    return (seq_t)k;
                }
            }
        }
        free(mark);
        L *= 2;
    }
}
