/*
 * A344605  Number of alternating patterns of length n, including pairs (x,x).
 * https://oeis.org/A344605
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Sum_{j=0..k} (-1)^(k-j)*binomial(k,j)*f(j,n)
 *            for n>=3, where f(j,n) is the number of strictly up-down
 *            alternating sequences of length n over [j] (by DP); a(0)=1,
 *            a(1)=1, a(2)=3
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 13, u64 n <= 21, u128 n <= 25,
 *            big any n
 * Validated: full, pass, 26 terms through n = 25 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A344605_f(idx_t m, idx_t n) {
    /* strictly alternating sequences of length n>=2 over [m] */
    seq_t *up = mem_new(seq_t, (size_t)m + 2);
    seq_t *dn = mem_new(seq_t, (size_t)m + 2);
    seq_t *nu = mem_new(seq_t, (size_t)m + 2);
    seq_t *nd = mem_new(seq_t, (size_t)m + 2);
    idx_t v, len;
    for (v = 1; v <= m; v++) {
        up[v] = (seq_t)(v - 1);
        dn[v] = (seq_t)(m - v);
    }
    for (len = 3; len <= n; len++) {
        seq_t s = 0;
        for (v = 1; v <= m; v++) {
            nu[v] = s;          /* sum of dn[u], u<v */
            s += dn[v];
        }
        s = 0;
        for (v = m; v >= 1; v--) {
            nd[v] = s;          /* sum of up[u], u>v */
            s += up[v];
        }
        for (v = 1; v <= m; v++) {
            up[v] = nu[v];
            dn[v] = nd[v];
        }
    }
    seq_t tot = 0;
    for (v = 1; v <= m; v++) tot += up[v] + dn[v];
    mem_free(up); mem_free(dn); mem_free(nu); mem_free(nd);
    return tot;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 1;
    if (n == 2) return 3;
    seq_t *f = mem_new(seq_t, (size_t)n + 1);
    seq_t *C = mem_new(seq_t, (size_t)n + 2);
    idx_t j, k;
    f[0] = 0;
    for (j = 1; j <= n; j++) f[j] = A344605_f(j, n);
    seq_t pos = 0, neg = 0;
    C[0] = 1;
    for (k = 0; k <= n; k++) {
        if (k > 0) {
            for (j = k; j >= 1; j--) C[j] += C[j - 1];
        }
        for (j = 0; j <= k; j++) {
            seq_t t = C[j] * f[j];
            if (((k - j) & 1) == 0) pos += t;
            else neg += t;
        }
    }
    mem_free(f); mem_free(C);
    return pos - neg;
}
