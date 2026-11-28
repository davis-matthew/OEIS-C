/*
 * A362723  a(n) = [x^n] ( E(x)/E(-x) )^n where E(x)= exp( Sum_{k >= 1}
 *          A005259(k)*x^k/k ).
 * https://oeis.org/A362723
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [x^n] G(x)^n, where G(x) = E(x)/E(-x) = exp( Sum_{k>=0}
 *            2*A005259(2k+1)*x^(2k+1)/(2k+1) ); the coefficients of G come
 *            from m*g(m) = Sum_{j odd, j<=m} 2*A005259(j)*g(m-j), g(0) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 12, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A005259_a(idx_t n) {
    seq_t t = 1;
    seq_t result = 1;
    for (idx_t k = 0; k < n; k++) {
        t = t * (seq_t)(n - k) / (seq_t)(k + 1);
        t = t * (seq_t)(n + k + 1) / (seq_t)(k + 1);
        result += t * t;
    }
    return result;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    size_t N = (size_t)n + 1;
    seq_t *s = mem_new(seq_t, N);   /* s[j] = 2*A005259(j) for odd j */
    seq_t *g = mem_new(seq_t, N);   /* coefficients of G */
    seq_t *p = mem_new(seq_t, N);   /* G^k truncated */
    seq_t *q = mem_new(seq_t, N);

    for (idx_t j = 1; j <= n; j += 2) s[j] = 2 * A005259_a(j);

    g[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        seq_t sum = 0;
        for (idx_t j = 1; j <= m; j += 2) sum += s[j] * g[m - j];
        g[m] = sum / (seq_t)m;
    }

    p[0] = 1;
    for (idx_t k = 0; k < n; k++) {
        for (idx_t d = 0; d <= n; d++) {
            seq_t acc = 0;
            for (idx_t i = 0; i <= d; i++) acc += p[i] * g[d - i];
            q[d] = acc;
        }
        for (idx_t d = 0; d <= n; d++) p[d] = q[d];
    }

    seq_t res = p[n];
    mem_free(s);
    mem_free(g);
    mem_free(p);
    mem_free(q);
    return res;
}
