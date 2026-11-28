/*
 * A174439  Partial sums of A001523.
 * https://oeis.org/A174439
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=0..n} A001523(i); with c(m) = Sum_{i=0..m}
 *            p(i)*p(m-i) (A000712), C(m) = Sum_{j<=m} c(j), a(n) = 1 +
 *            Sum_{k>=1, k(k+1)/2<=n} (-1)^(k+1) * C(n - k(k+1)/2)
 * Range:     u8 n <= 8, u16 n <= 21, u32 n <= 62, u64 n <= 204, u128 n <= 717,
 *            big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *a174439_C = NULL;
static idx_t a174439_len = 0;

static void a174439_ensure(idx_t n) {
    if (n < a174439_len) return;
    idx_t nl = n + 1;
    if (nl < 2 * a174439_len) nl = 2 * a174439_len;
    seq_t *p = mem_new(seq_t, (size_t)nl);
    for (idx_t m = 0; m < nl; m++) {
        if (m == 0) { p[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            seq_t t = p[m - g1];
            if (g2 <= m) t += p[m - g2];
            if (k & 1) pos += t; else neg += t;
        }
        p[m] = pos - neg;
    }
    seq_t *C = mem_new(seq_t, (size_t)nl);
    seq_t run = 0;
    for (idx_t m = 0; m < nl; m++) {
        seq_t s = 0;
        idx_t i = 0;
        for (; 2 * i < m; i++) s += p[i] * p[m - i];
        s += s;
        if (2 * i == m) s += p[i] * p[i];
        run += s;
        C[m] = run;
    }
    mem_free(p);
    mem_free(a174439_C);
    a174439_C = C;
    a174439_len = nl;
}

seq_t a(idx_t n) {
    a174439_ensure(n);
    seq_t pos = 1, neg = 0;
    for (idx_t k = 1;; k++) {
        idx_t T = k * (k + 1) / 2;
        if (T > n) break;
        seq_t v = a174439_C[n - T];
        if (k & 1) pos += v; else neg += v;
    }
    return pos - neg;
}
