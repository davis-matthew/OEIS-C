/*
 * A307401  G.f. A(x) satisfies: A(x) = 1 + Sum_{k>=1} k*x^k*A(x)^k/(1 +
 *          x^k*A(x)^k).
 * https://oeis.org/A307401
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/(n+1)) * [y^n] F(y)^(n+1), F(y) = 1 + Sum_{k>=1}
 *            A000593(k)*y^k (Lagrange inversion of A(x) =
 *            (1/x)*Series_Reversion(x/F(x)))
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A000593_a(idx_t n) {
    idx_t m = n;
    while ((m & 1) == 0) {
        m >>= 1;
    }
    seq_t result = 0;
    for (idx_t d = 1; d <= m; ++d) {
        if (m % d == 0) {
            result += (seq_t)d;
            idx_t complement = m / d;
            if (d < complement) {
                result += (seq_t)complement;
            }
        }
        if (d > m / d) break;
    }
    return result;
}

/* r = x*y truncated to degree n; uses tmp of size n+1 */
static void a307401_mul(seq_t *r, const seq_t *x, const seq_t *y, size_t n, seq_t *tmp) {
    for (size_t i = 0; i <= n; i++) tmp[i] = 0;
    for (size_t i = 0; i <= n; i++) {
        if (x[i] == 0) continue;
        for (size_t j = 0; i + j <= n; j++) {
            tmp[i + j] += x[i] * y[j];
        }
    }
    for (size_t i = 0; i <= n; i++) r[i] = tmp[i];
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    seq_t *base = mem_new(seq_t, N + 1);
    seq_t *res = mem_new(seq_t, N + 1);
    seq_t *tmp = mem_new(seq_t, N + 1);
    base[0] = 1;
    for (size_t k = 1; k <= N; k++) base[k] = A000593_a((idx_t)k);
    res[0] = 1;
    idx_t e = n + 1;
    while (e > 0) {
        if (e & 1) a307401_mul(res, res, base, N, tmp);
        e >>= 1;
        if (e > 0) a307401_mul(base, base, base, N, tmp);
    }
    seq_t out = res[N] / (seq_t)(n + 1);
    mem_free(base);
    mem_free(res);
    mem_free(tmp);
    return out;
}
