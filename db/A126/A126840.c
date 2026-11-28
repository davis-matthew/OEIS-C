/*
 * A126840  Ramanujan numbers (A000594) read mod 11^2.
 * https://oeis.org/A126840
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = tau(n) mod 121, where Sum_{n>=1} tau(n) x^n = x *
 *            (Sum_{m>=0} (-1)^m (2m+1) x^(m(m+1)/2))^8 (Jacobi), computed
 *            with coefficients reduced mod 121
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned *a126840_T = 0;
static idx_t a126840_cap = 0;

static void a126840_build(idx_t N) {
    size_t len = (size_t)N;
    unsigned *R = (unsigned *)calloc(len, sizeof(unsigned));
    unsigned *S = (unsigned *)calloc(len, sizeof(unsigned));
    size_t cnt = 0, m, i, k, step;
    while ((cnt * (cnt + 1)) / 2 < len) cnt++;
    size_t *tri = (size_t *)malloc(sizeof(size_t) * (cnt + 1));
    unsigned *w = (unsigned *)malloc(sizeof(unsigned) * (cnt + 1));
    for (m = 0; m < cnt; m++) {
        unsigned v = (unsigned)((2 * m + 1) % 121);
        tri[m] = m * (m + 1) / 2;
        w[m] = (m & 1) ? (121 - v) % 121 : v;
        R[tri[m]] = (R[tri[m]] + w[m]) % 121;
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < len; i++) S[i] = 0;
        for (i = 0; i < len; i++) {
            unsigned r = R[i];
            if (r == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < len; k++)
                S[i + tri[k]] += r * w[k];
        }
        for (i = 0; i < len; i++) S[i] %= 121;
        { unsigned *t = R; R = S; S = t; }
    }
    free(S);
    free(tri);
    free(w);
    if (a126840_T) free(a126840_T);
    a126840_T = R;
    a126840_cap = N;
}

seq_t a(idx_t n) {
    if (n > a126840_cap) {
        idx_t N = 2 * a126840_cap;
        if (N < 64) N = 64;
        if (N < n) N = n;
        a126840_build(N);
    }
    return (seq_t)a126840_T[n - 1];
}
