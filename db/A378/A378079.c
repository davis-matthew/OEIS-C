/*
 * A378079  Number of series-reduced noncrossing trees with n edges.
 * https://oeis.org/A378079
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] (1/(1 - g(x)) - g(x)^2), g = g.f. of A030980
 *            (offset 1: g(x) = x + 3x^3 + ...); A030980 via
 *            -2n(2n-1)a(n)+3n(n-2)a(n-1)+30(2n-3)(n-2)a(n-2)+76(n-2)(n-3)a(n-3)=0,
 *            a(1)=1,a(2)=0,a(3)=3
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 33, u128 n <= 56,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static void A378079_g(seq_t *g, idx_t n)
{
    for (idx_t k = 1; k <= n; ++k) {
        if (k == 1) g[1] = (seq_t)1;
        else if (k == 2) g[2] = (seq_t)0;
        else if (k == 3) g[3] = (seq_t)3;
        else {
            if (sizeof(seq_t) <= sizeof(unsigned long long)) {
                unsigned __int128 K = (unsigned __int128)k;
                unsigned __int128 n1 = 3 * K * (K - 2) * (unsigned __int128)g[k - 1];
                unsigned __int128 n2 = 30 * (2 * K - 3) * (K - 2) * (unsigned __int128)g[k - 2];
                unsigned __int128 n3 = 76 * (K - 2) * (K - 3) * (unsigned __int128)g[k - 3];
                g[k] = (seq_t)((n1 + n2 + n3) / (2 * K * (2 * K - 1)));
            } else {
                seq_t K = (seq_t)k;
                seq_t n1 = (seq_t)3 * K * (K - 2) * g[k - 1];
                seq_t n2 = (seq_t)30 * (2 * K - 3) * (K - 2) * g[k - 2];
                seq_t n3 = (seq_t)76 * (K - 2) * (K - 3) * g[k - 3];
                g[k] = (n1 + n2 + n3) / ((seq_t)2 * K * (2 * K - 1));
            }
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t *g = mem_new(seq_t, (size_t)n + 1);
    seq_t *h = mem_new(seq_t, (size_t)n + 1);
    A378079_g(g, n);
    h[0] = (seq_t)1;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t s = (seq_t)0;
        for (idx_t k = 1; k <= m; ++k) s += g[k] * h[m - k];
        h[m] = s;
    }
    seq_t g2 = (seq_t)0;
    for (idx_t i = 1; i < n; ++i) g2 += g[i] * g[n - i];
    seq_t r = h[n] - g2;
    mem_free(g);
    mem_free(h);
    return r;
}
