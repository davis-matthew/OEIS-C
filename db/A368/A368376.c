/*
 * A368376  Arises from enumeration of a certain class of zig-zag knight's
 *          paths on the square grid.
 * https://oeis.org/A368376
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f.: (x + x^2*R(x) + R(x)^2)*R(x)/x^3, R(x) = x*(A(x^2)-1),
 *            A(x) = g.f. of A004148 (a(n+1) = a(n) + Sum_{k=1..n-1}
 *            a(k)*a(n-1-k), a(0)=a(1)=1)
 * Range:     u8 n <= 16, u16 n <= 29, u32 n <= 42, u64 n <= 42, u128 n <= 42,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 42 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A368376_a(idx_t n) {
    long long m = (long long)n + 3;
    long long K = m / 2 + 1;
    seq_t *c = mem_new(seq_t, K + 2);
    c[0] = 1; c[1] = 1;
    for (long long i = 2; i <= K; i++) {
        c[i] = c[i-1];
        for (long long k = 1; k < i - 1; k++) c[i] += c[k] * c[i-2-k];
    }
    seq_t *r = mem_new(seq_t, m + 1);
    for (long long k = 1; 2*k + 1 <= m; k++) r[2*k+1] = c[k];
    seq_t *r2 = mem_new(seq_t, m + 1);
    for (long long i = 0; i <= m; i++) {
        if (r[i] == 0) continue;
        for (long long j = 0; i + j <= m; j++) {
            if (r[j] == 0) continue;
            r2[i+j] += r[i] * r[j];
        }
    }
    seq_t res = r[m-1];
    if (m >= 2) res += r2[m-2];
    for (long long i = 0; i <= m; i++) {
        if (r[i] == 0) continue;
        res += r[i] * r2[m - i];
    }
    mem_free(c); mem_free(r); mem_free(r2);
    return res;
}

seq_t a(idx_t n) {
    return A368376_a(n);
}
