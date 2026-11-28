/*
 * A014745  Duplicate of A004533.
 * https://oeis.org/A014745
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A004533(n) = [q^n] (theta2(q)^12 + theta3(q)^12 +
 *            theta4(q)^12)/2 = (n even ? [q^n] theta3^12 : 0) +
 *            2048*[q^(n-3)] (Sum_{k>=0} q^(k(k+1)))^12
 * Range:     i8 n <= 1, i16 n <= 5, i32 n <= 10, i64 n <= 10, i128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 10 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A004533_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A004533_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t A004533_coef12(idx_t m, int tri) {
    idx_t L = m + 1;
    idx_t cnt = 0, k;
    for (k = 1; ; k++) {
        idx_t e = tri ? k * (k + 1) : k * k;
        if (e > m) break;
        cnt++;
    }
    idx_t *pos = (idx_t *)malloc((cnt + 1) * sizeof(idx_t));
    for (k = 1; k <= cnt; k++) pos[k - 1] = tri ? k * (k + 1) : k * k;
    int w = tri ? 1 : 2;

    seq_t *g = A004533_alloc_zero(L);
    seq_t *h = A004533_alloc_zero(L);
    g[0] = 1;
    int step;
    for (step = 0; step < 12; step++) {
        idx_t i;
        for (i = 0; i < L; i++) {
            seq_t acc = g[i];
            idx_t j;
            for (j = 0; j < cnt && pos[j] <= i; j++)
                acc += g[i - pos[j]] * w;
            h[i] = acc;
        }
        seq_t *t = g; g = h; h = t;
    }
    seq_t r = g[m];
    A004533_release(g, L);
    A004533_release(h, L);
    free(pos);
    return r;
}

static seq_t A004533_a(idx_t n) {
    seq_t r = 0;
    if (n % 2 == 0) r += A004533_coef12(n, 0);
    if (n >= 3) r += A004533_coef12(n - 3, 1) * 2048;
    return r;
}

seq_t a(idx_t n) {
    return A004533_a(n);
}
