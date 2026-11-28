/*
 * A305547  Expansion of e.g.f. Product_{k>=1} (1 + (exp(x) - 1)^k/k!).
 * https://oeis.org/A305547
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k)*A007837(k), where A007837 has
 *            e.g.f. Product_{m>=1} (1+x^m/m!)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 21, u128 n <= 35,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

static seq_t *A305547_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A305547_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t *A007837_cache = NULL;
static idx_t A007837_len = 0;

static void A007837_build(idx_t N) {
    seq_t *f = A305547_alloc_zero(N + 1);
    seq_t *c = A305547_alloc_zero(N + 1);
    idx_t i, m;
    f[0] = 1;
    for (m = 1; m <= N; m++) {
        c[m] = 1;
        for (i = m + 1; i <= N; i++) {
            uint64_t d = i - m;
            uint64_t g = gcd_u64(i, d);
            seq_t t = c[i - 1] / (seq_t)(d / g);
            c[i] = t * (seq_t)(i / g);
        }
        for (i = N; i >= m; i--) {
            if (f[i - m] != 0)
                f[i] += c[i] * f[i - m];
            if (i == m) break;
        }
    }
    A305547_release(c, N + 1);
    if (A007837_cache) A305547_release(A007837_cache, A007837_len);
    A007837_cache = f;
    A007837_len = N + 1;
}

static seq_t A007837_a(idx_t n) {
    if (n >= A007837_len) {
        idx_t N = n;
        idx_t grow = A007837_len + A007837_len / 2;
        if (grow > N) N = grow;
        if (N < 16) N = 16;
        A007837_build(N);
    }
    return A007837_cache[n];
}

seq_t a(idx_t n) {
    seq_t *s = A305547_alloc_zero(n + 1);
    idx_t i, k;
    seq_t res = 0;
    s[0] = 1;
    for (i = 1; i <= n; i++) {
        for (k = i; k >= 1; k--)
            s[k] = (seq_t)k * s[k] + s[k - 1];
        s[0] = 0;
    }
    for (k = 0; k <= n; k++)
        res += s[k] * A007837_a(k);
    A305547_release(s, n + 1);
    return res;
}
