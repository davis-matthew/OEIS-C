/*
 * A299165  a(n) = A000594(n) mod n*(n+1).
 * https://oeis.org/A299165
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000594(n) mod n*(n+1), where A000594: G.f.
 *            x*Product_{k>=1}(1-x^k)^24 = x*(Sum_{m>=0} (-1)^m (2m+1)
 *            x^(m(m+1)/2))^8; the series is computed with all coefficients
 *            reduced mod n*(n+1)
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 4716, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 2857
 * Validated: full, timeout, 2857 terms through n = 2857 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t a299165_addterm(seq_t s, seq_t r, idx_t w, int neg, seq_t mod) {
    seq_t t = (r * (seq_t)w) % mod;
    if (neg) {
        return (s + mod - t) % mod;
    }
    return (s + t) % mod;
}

seq_t a(idx_t n) {
    seq_t mod = (seq_t)n * ((seq_t)n + 1);
    idx_t N = n;
    idx_t cnt = 0, m, i, k, step;
    while ((cnt * (cnt + 1)) / 2 < N) cnt++;
    idx_t *tri = (idx_t *)malloc(sizeof(idx_t) * (size_t)(cnt + 1));
    idx_t *wt = (idx_t *)malloc(sizeof(idx_t) * (size_t)(cnt + 1));
    int *neg = (int *)malloc(sizeof(int) * (size_t)(cnt + 1));
    seq_t *R = mem_new(seq_t, (size_t)N);
    seq_t *S = mem_new(seq_t, (size_t)N);
    for (m = 0; m < cnt; m++) {
        tri[m] = m * (m + 1) / 2;
        wt[m] = 2 * m + 1;
        neg[m] = (int)(m & 1);
        R[(size_t)tri[m]] = a299165_addterm((seq_t)0, (seq_t)1, wt[m], neg[m], mod);
    }
    for (step = 0; step < 7; step++) {
        for (i = 0; i < N; i++) S[(size_t)i] = 0;
        for (i = 0; i < N; i++) {
            if (R[(size_t)i] == 0) continue;
            for (k = 0; k < cnt && i + tri[k] < N; k++) {
                S[(size_t)(i + tri[k])] = a299165_addterm(S[(size_t)(i + tri[k])], R[(size_t)i], wt[k], neg[k], mod);
            }
        }
        seq_t *t = R; R = S; S = t;
    }
    seq_t res = R[(size_t)(N - 1)] % mod;
    free(tri);
    free(wt);
    free(neg);
    mem_free(R);
    mem_free(S);
    return res;
}
