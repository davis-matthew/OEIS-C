/*
 * A034601  Theta series of (putative) extremal 2-modular even lattice in
 *          dimension 28.
 * https://oeis.org/A034601
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. t(x)^7 - 168*t(x)^3*d(x), t = A004011 (theta of D4), d =
 *            A002288
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 6, u64 n <= 15, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void A002288_mul_cube(seq_t *T, idx_t L, idx_t s) {
    for (idx_t i = L; i-- > 0;) {
        seq_t acc = T[i];
        for (idx_t k = 1;; k++) {
            idx_t e = s * (k * (k + 1) / 2);
            if (e > i) break;
            if (k & 1) acc -= T[i - e] * (seq_t)(2 * k + 1);
            else       acc += T[i - e] * (seq_t)(2 * k + 1);
        }
        T[i] = acc;
    }
}

static void A002288_mul_pent(seq_t *T, idx_t L, idx_t s) {
    for (idx_t i = L; i-- > 0;) {
        seq_t acc = T[i];
        for (idx_t k = 1;; k++) {
            idx_t e1 = s * (k * (3 * k - 1) / 2);
            if (e1 > i) break;
            idx_t e2 = s * (k * (3 * k + 1) / 2);
            if (k & 1) {
                acc -= T[i - e1];
                if (e2 <= i) acc -= T[i - e2];
            } else {
                acc += T[i - e1];
                if (e2 <= i) acc += T[i - e2];
            }
        }
        T[i] = acc;
    }
}

static seq_t A004011_a(idx_t n) {
    if (n == 0) return 1;
    seq_t odd = (seq_t)n;
    while (odd % 2 == 0) odd /= 2;
    seq_t sum = 0;
    for (seq_t i = 1; i * i <= odd; i += 2) {
        if (odd % i == 0) {
            sum += i;
            if (i != odd / i) sum += odd / i;
        }
    }
    return 24 * sum;
}

static void A034601_conv(const seq_t *x, const seq_t *y, seq_t *out, idx_t L) {
    for (idx_t k = 0; k < L; k++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= k; i++) s += x[i] * y[k - i];
        out[k] = s;
    }
}

static seq_t *A034601_res = NULL;
static idx_t A034601_len = 0;

static void A034601_build(idx_t need) {
    idx_t L = need;
    if (A034601_len > 0 && 2 * A034601_len > L) L = 2 * A034601_len;

    seq_t *t = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) t[i] = A004011_a(i);

    seq_t *Q = mem_new(seq_t, L);
    for (idx_t i = 0; i < L; i++) Q[i] = 0;
    Q[0] = 1;
    A002288_mul_cube(Q, L, 1);
    A002288_mul_pent(Q, L, 1);
    A002288_mul_cube(Q, L, 2);
    A002288_mul_pent(Q, L, 2);

    seq_t *d = mem_new(seq_t, L);
    d[0] = 0;
    for (idx_t m = 1; m < L; m++) {
        seq_t s = 0;
        idx_t N = m - 1;
        for (idx_t i = 0; i <= N; i++) s += Q[i] * Q[N - i];
        d[m] = s;
    }

    seq_t *t2 = mem_new(seq_t, L);
    seq_t *t3 = mem_new(seq_t, L);
    seq_t *t6 = mem_new(seq_t, L);
    seq_t *t7 = mem_new(seq_t, L);
    seq_t *td = mem_new(seq_t, L);
    A034601_conv(t, t, t2, L);
    A034601_conv(t2, t, t3, L);
    A034601_conv(t3, t3, t6, L);
    A034601_conv(t6, t, t7, L);
    A034601_conv(t3, d, td, L);

    seq_t *R = mem_new(seq_t, L);
    for (idx_t k = 0; k < L; k++) R[k] = t7[k] - (seq_t)168 * td[k];

    mem_free(t); mem_free(Q); mem_free(d);
    mem_free(t2); mem_free(t3); mem_free(t6); mem_free(t7); mem_free(td);
    if (A034601_res) mem_free(A034601_res);
    A034601_res = R;
    A034601_len = L;
}

seq_t a(idx_t n) {
    if (n + 1 > A034601_len) A034601_build(n + 1);
    return A034601_res[n];
}
