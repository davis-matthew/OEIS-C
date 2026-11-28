/*
 * A373451  Number T(n,k) of (binary) heaps of length n whose element set
 *          equals [k]; triangle T(n,k), n>=0, 0<=k<=n, read by rows.
 * https://oeis.org/A373451
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = Sum_{j=0..k} (-1)^j*binomial(k,j)*B(n,k-j), B(n,v) =
 *            number of max-heaps of length n with values in [v]; a(m) =
 *            T(n,k) with m = n(n+1)/2 + k
 * Range:     u8 n <= 31, u16 n <= 61, u32 n <= 144, u64 n <= 338,
 *            u128 n <= 843, big any n
 * Validated: full, pass, 11476 terms through n = 11475 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A373451_get(seq_t **tab, idx_t s, idx_t K)
{
    if (tab[s]) return tab[s];
    seq_t *F = mem_new(seq_t, K + 1);
    idx_t v;
    if (s == 0) {
        for (v = 0; v <= K; v++) F[v] = 1;
    } else {
        idx_t l = 0, r = 0;
        if (s > 1) {
            idx_t h = 0;
            while (((idx_t)2 << h) <= s) h++;      /* h = floor(log2 s) */
            idx_t last = s - (((idx_t)1 << h) - 1);
            idx_t half = (idx_t)1 << (h - 1);
            l = (half - 1) + (last < half ? last : half);
            r = s - 1 - l;
        }
        seq_t *pl = A373451_get(tab, l, K);
        seq_t *pr = A373451_get(tab, r, K);
        F[0] = 0;
        for (v = 1; v <= K; v++) F[v] = F[v - 1] + pl[v] * pr[v];
    }
    tab[s] = F;
    return F;
}

seq_t a(idx_t m)
{
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= m) n++;
    idx_t k = m - n * (n + 1) / 2;

    seq_t **tab = (seq_t **)calloc((size_t)n + 1, sizeof(seq_t *));
    seq_t *F = A373451_get(tab, n, k);

    seq_t pos = 0, neg = 0, c = 1;
    for (idx_t j = 0; j <= k; j++) {
        seq_t term = c * F[k - j];
        if ((j & 1) == 0) pos += term; else neg += term;
        c = c * (seq_t)(k - j) / (seq_t)(j + 1);
    }
    for (idx_t s = 0; s <= n; s++) {
        if (tab[s]) mem_free(tab[s]);
    }
    free(tab);
    return pos - neg;
}
