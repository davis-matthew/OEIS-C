/*
 * A185812  Riordan array ( 1/(1-x), x*A005043(x) ).
 * https://oeis.org/A185812
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   R(n,k) = Sum_{m=0..n-k} [x^m] f(x)^k for k>0, R(n,0) = 1, f = g.f. of A005043.
 *            Big build: m*g(m) = Sum_{i=1..m} ((k+1)*i - m)*f(i)*g(m-i), g = f^k.  Fixed
 *            widths: A005043 from the Motzkin numbers (R(m+1) = M(m) - R(m), M(m) =
 *            M(m-1) + Sum M(i)M(m-2-i)) and f^k by repeated truncated products, so only
 *            sums and products are used (exact mod 2^w).  idx = n(n+1)/2 + k
 * Range:     u8 n <= 55, u16 n <= 136, u32 n <= 378, u64 n <= 1176,
 *            u128 n <= 1274, big any n
 * Validated: full, pass, 1275 terms through n = 1274 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

#ifdef __cplusplus
static seq_t *A005043_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A005043_memo = NULL;
static idx_t A005043_memo_len = 0;

static seq_t A005043_a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 0;

    if (A005043_memo_len == 0) {
        A005043_memo = A005043_grow_zero(A005043_memo, 0, 2);
        A005043_memo[0] = 1;
        A005043_memo[1] = 0;
        A005043_memo_len = 2;
    }
    if (n >= A005043_memo_len) {
        A005043_memo = A005043_grow_zero(A005043_memo, A005043_memo_len, n + 1);
        for (idx_t i = A005043_memo_len; i <= n; i++) {
            idx_t g = (i & 1) ? 2 : 1;
            seq_t p = (seq_t)((i - 1) / g);
            seq_t m = (seq_t)((i + 1) / g);
            seq_t q1 = A005043_memo[i - 1] / m, r1 = A005043_memo[i - 1] % m;
            seq_t q2 = A005043_memo[i - 2] / m, r2 = A005043_memo[i - 2] % m;
            seq_t q = 2 * q1 + 3 * q2 + (2 * r1 + 3 * r2) / m;
            A005043_memo[i] = p * q;
        }
        A005043_memo_len = n + 1;
    }
    return A005043_memo[n];
}

seq_t a(idx_t idx) {
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= idx) n++;
    idx_t k = idx - n * (n + 1) / 2;
    if (k == 0) return 1;
    idx_t M = n - k;

    seq_t *f = mem_new(seq_t, (size_t)(M + 1));
    seq_t *g = mem_new(seq_t, (size_t)(M + 1));
    for (idx_t i = 0; i <= M; i++) f[i] = A005043_a(i);
    g[0] = 1;
    seq_t total = 1;
    for (idx_t m = 1; m <= M; m++) {
        seq_t P = 0, Q = 0;
        for (idx_t i = 1; i <= m; i++) {
            idx_t pos = (k + 1) * i;
            seq_t t;
            if (pos >= m) {
                t = (seq_t)(pos - m) * f[i] * g[m - i];
                P += t;
            } else {
                t = (seq_t)(m - pos) * f[i] * g[m - i];
                Q += t;
            }
        }
        g[m] = (P - Q) / (seq_t)m;
        total += g[m];
    }
    mem_free(f);
    mem_free(g);
    return total;
}
#else
seq_t a(idx_t idx) {
    idx_t n = 0;
    while ((n + 1) * (n + 2) / 2 <= idx) n++;
    idx_t k = idx - n * (n + 1) / 2;
    if (k == 0) return 1;
    idx_t M = n - k;

    seq_t *mo = mem_new(seq_t, (size_t)(M + 2));
    seq_t *f = mem_new(seq_t, (size_t)(M + 2));
    seq_t *g = mem_new(seq_t, (size_t)(M + 1));
    seq_t *h = mem_new(seq_t, (size_t)(M + 1));
    mo[0] = 1;
    for (idx_t i = 1; i <= M; i++) {
        seq_t s = mo[i - 1];
        for (idx_t j = 0; j + 2 <= i; j++) s += mo[j] * mo[i - 2 - j];
        mo[i] = s;
    }
    f[0] = 1;
    for (idx_t i = 0; i < M; i++) f[i + 1] = mo[i] - f[i];
    for (idx_t i = 0; i <= M; i++) g[i] = (i == 0);
    for (idx_t e = 0; e < k; e++) {
        for (idx_t i = 0; i <= M; i++) {
            seq_t s = 0;
            for (idx_t j = 0; j <= i; j++) s += g[j] * f[i - j];
            h[i] = s;
        }
        for (idx_t i = 0; i <= M; i++) g[i] = h[i];
    }
    seq_t total = 0;
    for (idx_t i = 0; i <= M; i++) total += g[i];
    mem_free(mo); mem_free(f); mem_free(g); mem_free(h);
    return total;
}
#endif
