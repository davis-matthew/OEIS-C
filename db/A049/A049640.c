/*
 * A049640  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A049639.
 * https://oeis.org/A049640
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), with T(i,j) =
 *            f(floor(i/2),floor(j/2)), f(A,B) = [A>=1] + [B>=1] + #{1<=x<=A,
 *            1<=y<=B : gcd(x,y)=1} = [A>=1] + [B>=1] + Sum_{d>=1}
 *            mu(d)*floor(A/d)*floor(B/d)
 * Range:     u8 n <= 19, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: full, pass, 76 terms through n = 75 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int *mu_tab = NULL;
static idx_t mu_size = 0;

static void mu_build(idx_t m) {
    if (mu_tab != NULL && m < mu_size) return;
    idx_t sz = m + 2;
    int *t = (int *)malloc((size_t)sz * sizeof(int));
    if (!t) return;
    for (idx_t i = 0; i < sz; ++i) t[i] = 0;
    t[1] = 1;
    for (idx_t i = 1; i < sz; ++i) {
        if (t[i] == 0) continue;
        for (idx_t j = 2 * i; j < sz; j += i) t[j] -= t[i];
    }
    free(mu_tab);
    mu_tab = t;
    mu_size = sz;
}

seq_t a(idx_t n) {
    idx_t half = n / 2;
    mu_build(half);
    seq_t total = 0;
    for (idx_t i = 0; i <= n; ++i) {
        idx_t A = i / 2, B = (n - i) / 2;
        idx_t m = A < B ? A : B;
        seq_t pos = 0, neg = 0;
        for (idx_t d = 1; d <= m; ++d) {
            int mu = mu_tab[d];
            if (mu == 0) continue;
            seq_t term = (seq_t)(A / d) * (seq_t)(B / d);
            if (mu > 0) pos += term; else neg += term;
        }
        seq_t f = pos - neg;
        if (A >= 1) f += 1;
        if (B >= 1) f += 1;
        total += f;
    }
    return total;
}
