/*
 * A039979  An example of a d-perfect sequence.
 * https://oeis.org/A039979
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007440(n) mod 3, with A007440(n) =
 *            (1/n)*Sum_{m=1..floor((n+1)/2)} (-1)^(n-m) *
 *            n!/(m!*(m-1)!*(n-2m+1)!), computed 3-adically; a(1) = 1
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static long long a039979_inv(long long a, long long m) {
    long long g = m, x = 0, y = 1, r = a;
    while (r != 0) {
        long long q = g / r;
        long long t = g - q * r; g = r; r = t;
        t = x - q * y; x = y; y = t;
    }
    x %= m;
    if (x < 0) x += m;
    return x;
}

seq_t a(idx_t n) {
    unsigned long long N = (unsigned long long)n;
    int e = 0;
    unsigned long long w = N;
    unsigned long long p3e = 1;
    while (w % 3 == 0) { w /= 3; e++; p3e *= 3; }
    unsigned long long M = p3e * 3;
    unsigned long long *fu = (unsigned long long *)malloc((N + 1) * sizeof(unsigned long long));
    unsigned int *fv = (unsigned int *)malloc((N + 1) * sizeof(unsigned int));
    fu[0] = 1 % M; fv[0] = 0;
    for (unsigned long long i = 1; i <= N; i++) {
        unsigned long long u = i; unsigned int v = 0;
        while (u % 3 == 0) { u /= 3; v++; }
        fu[i] = (fu[i - 1] * (u % M)) % M;
        fv[i] = fv[i - 1] + v;
    }
    unsigned long long S = 0;
    for (unsigned long long m = 1; 2 * m <= N + 1; m++) {
        unsigned long long r = N - 2 * m + 1;
        long long vt = (long long)fv[N] - (long long)fv[m] - (long long)fv[m - 1] - (long long)fv[r];
        if (vt > e) continue;
        unsigned long long den = (fu[m] * fu[m - 1]) % M;
        den = (den * fu[r]) % M;
        unsigned long long t = (fu[N] * (unsigned long long)a039979_inv((long long)den, (long long)M)) % M;
        for (long long i = 0; i < vt; i++) t = (t * 3) % M;
        if (((N - m) & 1) == 0) S = (S + t) % M;
        else S = (S + M - t) % M;
    }
    free(fu);
    free(fv);
    unsigned long long q = (S / p3e) % 3;
    unsigned long long res = (q * (w % 3)) % 3;
    return (seq_t)res;
}
