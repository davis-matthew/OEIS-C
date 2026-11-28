/*
 * A362725  a(n) = [x^n] E(x)^n, where E(x) = exp( Sum_{k >= 1}
 *          A005259(k)*x^k/k ).
 * https://oeis.org/A362725
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = [x^n] E(x)^n with E(x) = exp(Sum_{k>=1}
 *            A005259(k)*x^k/k). With G(x) = E(x)^n = Sum g(m) x^m: g(0) = 1,
 *            m*g(m) = n * Sum_{k=1..m} A005259(k)*g(m-k); a(n) = g(n)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 6, u64 n <= 13, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 18 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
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

static idx_t A362725_gcd(idx_t x, idx_t y) {
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t *ap = mem_new(seq_t, (size_t)n + 1);
    seq_t *g = mem_new(seq_t, (size_t)n + 1);
    for (idx_t k = 1; k <= n; k++) ap[k] = A005259_a(k);
    g[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        seq_t s = 0;
        for (idx_t k = 1; k <= m; k++) s += ap[k] * g[m - k];
        /* g[m] = s*n/m; (m/d) divides s where d = gcd(n,m) */
        idx_t d = A362725_gcd(n, m);
        g[m] = (s / (seq_t)(m / d)) * (seq_t)(n / d);
    }
    seq_t r = g[n];
    mem_free(ap);
    mem_free(g);
    return r;
}
