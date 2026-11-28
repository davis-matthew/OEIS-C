/*
 * A166378  Exponential Riordan array [1+x^2*sec(x), x].
 * https://oeis.org/A166378
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,k) = [k<=n]*g(n-k)*C(n,k), g(m)=0 for odd m, g(0)=1,
 *            g(2j)=2j*(2j-1)*E(2j-2) with E the secant/zigzag numbers (e.g.f.
 *            1+x^2*sec(x)); triangle read by rows, a(n) = T(r,k) with
 *            r(r+1)/2 <= n
 * Range:     u8 n <= 28, u16 n <= 54, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

/* Zigzag (Euler up/down) number A000111(N) via Seidel-Entringer, additions only */
static seq_t A166378_zigzag(idx_t N) {
    size_t sz = (size_t)N + 2;
    seq_t *prev = mem_new(seq_t, sz);
    seq_t *cur = mem_new(seq_t, sz);
    if (!prev || !cur) abort();
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= (size_t)N; ++i) {
        cur[0] = (seq_t)0;
        for (size_t k = 1; k <= i; ++k) {
            cur[k] = cur[k - 1] + prev[i - k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[(size_t)N];
    mem_free(prev);
    mem_free(cur);
    return res;
}

static seq_t A166378_g(idx_t m) {
    if (m == 0) return (seq_t)1;
    if (m & 1) return (seq_t)0;
    seq_t z = A166378_zigzag(m - 2);
    return (seq_t)m * ((seq_t)m - 1) * z;
}

static seq_t A166378_binom(idx_t n, idx_t k) {
    if (k > n - k) k = n - k;
    seq_t r = (seq_t)1;
    for (idx_t i = 0; i < k; ++i) {
        r = r * ((seq_t)(n - i)) / ((seq_t)(i + 1));
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        ++r;
    }
    idx_t k = n - start;
    idx_t d = r - k;
    if (d & 1) return (seq_t)0;
    return A166378_g(d) * A166378_binom(r, k);
}
