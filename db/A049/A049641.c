/*
 * A049641  a(n) = Sum_{i=0..n} ((-1)^i)*T(i,n-i), array T as in A049639.
 * https://oeis.org/A049641
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} (-1)^i * T(i,n-i), T as in A049639 with
 *            T(i,j) = C(floor(i/2),floor(j/2)) + [i>=2] + [j>=2], where
 *            C(x,y) = #{1<=a<=x, 1<=b<=y : gcd(a,b)=1}; a(n)=0 for odd n by
 *            symmetry
 * Range:     u8 n <= 57, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: full, pass, 76 terms through n = 75 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static unsigned A049641_gcd(unsigned a, unsigned b) {
    while (b) { unsigned t = a % b; a = b; b = t; }
    return a;
}

seq_t a(idx_t n) {
    if (n & 1) return (seq_t)0;
    size_t m = (size_t)(n >> 1);
    size_t w = m + 1;
    unsigned long long *P = (unsigned long long *)calloc(w * w, sizeof(unsigned long long));
    if (!P) return (seq_t)0;
    for (size_t x = 0; x <= m; ++x) {
        for (size_t y = 0; y <= m; ++y) {
            unsigned long long v = 0;
            if (x > 0 && y > 0 && A049641_gcd((unsigned)x, (unsigned)y) == 1) v = 1;
            if (x > 0) v += P[(x - 1) * w + y];
            if (y > 0) v += P[x * w + y - 1];
            if (x > 0 && y > 0) v -= P[(x - 1) * w + y - 1];
            P[x * w + y] = v;
        }
    }
    long long total = 0;
    size_t N = (size_t)n;
    for (size_t i = 0; i <= N; ++i) {
        size_t ia = i >> 1, ja = (N - i) >> 1;
        long long t = (long long)P[ia * w + ja];
        if (ia >= 1) t += 1;
        if (ja >= 1) t += 1;
        if (i & 1) total -= t; else total += t;
    }
    free(P);
    return (seq_t)total;
}
