/*
 * A100506  Bisection of A001523.
 * https://oeis.org/A100506
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A001523(2n+1), where A001523 has g.f. 1 + (Sum_{k>0}
 *            -(-1)^k x^(k(k+1)/2)) / (Product_{k>0} (1-x^k))^2
 * Range:     u8 n <= 4, u16 n <= 12, u32 n <= 34, u64 n <= 110, u128 n <= 379,
 *            big any n
 * Validated: full, pass, 5001 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *a100506_P = NULL;
static idx_t a100506_plen = 0;

static void a100506_ensure(idx_t n) {
    if (n < a100506_plen) return;
    idx_t nl = n + 1;
    if (nl < 2 * a100506_plen) nl = 2 * a100506_plen;
    seq_t *q = mem_new(seq_t, (size_t)nl);
    for (idx_t i = 0; i < a100506_plen; i++) q[i] = a100506_P[i];
    mem_free(a100506_P);
    a100506_P = q;
    for (idx_t m = a100506_plen; m < nl; m++) {
        if (m == 0) { q[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            seq_t t = q[m - g1];
            if (g2 <= m) t += q[m - g2];
            if (k & 1) pos += t; else neg += t;
        }
        q[m] = pos - neg;
    }
    a100506_plen = nl;
}

static seq_t a100506_p2(idx_t m) {
    const seq_t *P = a100506_P;
    seq_t s = 0;
    idx_t i = 0;
    for (; 2 * i < m; i++) s += P[i] * P[m - i];
    s += s;
    if (2 * i == m) s += P[i] * P[i];
    return s;
}

static seq_t A001523_a(idx_t n) {
    if (n == 0) return 1;
    a100506_ensure(n);
    seq_t pos = 0, neg = 0;
    for (idx_t k = 1;; k++) {
        idx_t T = k * (k + 1) / 2;
        if (T > n) break;
        seq_t v = a100506_p2(n - T);
        if (k & 1) pos += v; else neg += v;
    }
    return pos - neg;
}

seq_t a(idx_t n) {
    return A001523_a(2 * n + 1);
}
