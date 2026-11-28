/*
 * A151334  Duplicate of A005789.
 * https://oeis.org/A151334
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = 2*(3*n)!/(n!*(n+1)!*(n+2)!), computed via Legendre prime
 *            exponents (A151334 duplicates A005789)
 * Range:     i8 n <= 3, i16 n <= 5, i32 n <= 9, i64 n <= 13, i128 n <= 13,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 13 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static long long A005789_vfact(uint64_t m, uint64_t p) {
    long long e = 0;
    while (m > 0) {
        m /= p;
        e += (long long)m;
    }
    return e;
}

static seq_t A005789_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    uint64_t lim = 3 * (uint64_t)n;
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    seq_t r = (seq_t)1;
    for (uint64_t p = 2; p <= lim; p++) {
        if (comp[p]) continue;
        for (uint64_t q = p * p; q <= lim; q += p) comp[q] = 1;
        long long e = A005789_vfact(lim, p) - A005789_vfact(n, p)
                    - A005789_vfact(n + 1, p) - A005789_vfact(n + 2, p);
        if (p == 2) e += 1;
        for (long long i = 0; i < e; i++) r *= (seq_t)p;
    }
    free(comp);
    return r;
}

seq_t a(idx_t n) {
    return A005789_a(n);
}
