/*
 * A383454  Row 1 of the array in A383453.
 * https://oeis.org/A383454
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = (3n+5)! / ((2n+5)*(n+2)*(2n+3)!*n!), i.e. A383453 entry
 *            at (m2,m3)=(1,n)
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 5, u64 n <= 5, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 5 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static idx_t A383454_leg(idx_t n, idx_t p) {
    idx_t e = 0;
    while (n) { n /= p; e += n; }
    return e;
}

static idx_t A383454_val(idx_t v, idx_t p) {
    idx_t e = 0;
    while (v % p == 0) { v /= p; e++; }
    return e;
}

seq_t a(idx_t n) {
    idx_t N = 3 * n + 5;
    idx_t D = 2 * n + 3;
    idx_t B = 2 * n + 5;
    idx_t C = n + 2;
    char *comp = (char *)calloc((size_t)N + 1, 1);
    seq_t result = 1;
    for (idx_t p = 2; p <= N; ++p) {
        if (comp[p]) continue;
        for (idx_t j = p * p; j <= N; j += p) comp[j] = 1;
        long long e = (long long)A383454_leg(N, p)
                    - (long long)A383454_leg(D, p)
                    - (long long)A383454_leg(n, p);
        if (p <= B) e -= (long long)A383454_val(B, p);
        if (p <= C) e -= (long long)A383454_val(C, p);
        for (long long k = 0; k < e; ++k) result = result * (seq_t)p;
    }
    free(comp);
    return result;
}
