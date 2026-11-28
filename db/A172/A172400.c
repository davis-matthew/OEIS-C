/*
 * A172400  G.f.: 1/(1-x) = (1-x*y) * Sum_{k>=0} Sum_{n>=k}
 *          T(n,k)*x^n*y^k/(1+x)^(2^n-2^k).
 * https://oeis.org/A172400
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   for each k, Sum_{n>=k} T(n,k)*x^n*(1+x)^(-2^n) =
 *            x^k*(1+x)^(-2^k)/(1-x), solved coefficient by coefficient for
 *            T(n,k); the triangle is read by rows, a(n(n+1)/2+k) = T(n,k)
 * Range:     u8 n <= 14, u16 n <= 27, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A172400_tri(idx_t N, idx_t k) {
    idx_t W = N + 1;
    seq_t *c = mem_new(seq_t, (size_t)((N + 1) * W));
    seq_t *T = mem_new(seq_t, (size_t)(N + 1));
    idx_t m, i, j, n;
    seq_t res;
    /* c[m][j] = |coeff of x^j in (1+x)^(-2^m)| = C(2^m+j-1, j) */
    for (j = 0; j <= N; j++) c[j] = 1;
    for (m = 0; m < N; m++) {
        for (j = 0; j <= N; j++) {
            seq_t s = 0;
            for (i = 0; i <= j; i++) s += c[m * W + i] * c[m * W + (j - i)];
            c[(m + 1) * W + j] = s;
        }
    }
    for (n = k; n <= N; n++) {
        seq_t pos = 0, neg = 0;
        for (i = 0; i <= n - k; i++) {
            if (i & 1) neg += c[k * W + i];
            else pos += c[k * W + i];
        }
        for (m = k; m < n; m++) {
            seq_t t = T[m] * c[m * W + (n - m)];
            if ((n - m) & 1) pos += t;
            else neg += t;
        }
        T[n] = pos - neg;
    }
    res = T[N];
    mem_free(c);
    mem_free(T);
    return res;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    return A172400_tri(r, k);
}
