/*
 * A036670  G.f.: A(x) = x*cycle_index(S5, B(x)-1), where B(x) is g.f. for
 *          A000598.
 * https://oeis.org/A036670
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^(n-1) y^5] Prod_{i>=1} (1 - y*x^i)^(-b(i)), where b =
 *            A000598, i.e. a(n) = [x^(n-1)] Z(S5; B(x)-1) for n >= 1. Each
 *            weight i contributes multichoose(b(i), j) ways to pick j trees
 *            of size i
 * Range:     u8 n <= 12, u16 n <= 18, u32 n <= 30, u64 n <= 52, u128 n <= 95,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A598_A_ = NULL;
static seq_t *A598_H2_ = NULL;
static idx_t A598_cap_ = 0;
static idx_t A598_done_ = 0;
static int A598_fixed_ = -1;
static seq_t A598_inv3_;

static void A598_init(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x *= 2;
    A598_fixed_ = (x == 0) ? 1 : 0;
    if (A598_fixed_) {
        seq_t v = 1;
        for (i = 0; i < 8; i++) {
            seq_t t = (seq_t)3 * v;
            t = (seq_t)2 - t;
            v = (seq_t)(v * t);
        }
        A598_inv3_ = v;
    }
}

static void A598_ensure(idx_t len) {
    if (len <= A598_cap_) return;
    idx_t nc = A598_cap_ * 2;
    if (nc < len) nc = len;
    if (nc < 16) nc = 16;
    A598_A_ = mem_resize(seq_t, A598_A_, nc);
    A598_H2_ = mem_resize(seq_t, A598_H2_, nc);
    A598_cap_ = nc;
}

static seq_t A000598_a(idx_t n) {
    if (A598_fixed_ < 0) A598_init();
    if (n < A598_done_) return A598_A_[n];
    A598_ensure(n + 1);
    for (idx_t m = A598_done_; m <= n; m++) {
        if (m == 0) {
            A598_A_[0] = 1;
            continue;
        }
        idx_t s = m - 1;
        seq_t h = 0;
        for (idx_t i = 0; 2 * i < s; i++) h += A598_A_[i] * A598_A_[s - i];
        if (s % 2 == 0) {
            seq_t c = A598_A_[s / 2];
            if (c % 2 == 0) h += (c / 2) * (c + 1);
            else h += c * ((c + 1) / 2);
        }
        A598_H2_[s] = h;
        seq_t t = 0;
        for (idx_t k = 0; k <= s; k++) t += A598_A_[k] * A598_H2_[s - k];
        for (idx_t j = 0; 2 * j <= s; j++) t += A598_A_[j] * A598_A_[s - 2 * j];
        if (s % 3 == 0) t += A598_A_[s / 3];
        if (A598_fixed_) A598_A_[m] = (seq_t)(t * A598_inv3_);
        else A598_A_[m] = t / 3;
    }
    A598_done_ = n + 1;
    return A598_A_[n];
}

/* binomial(c+j-1, j) for small j (<= 5), dividing j! out of the factors
   one prime at a time so no intermediate exceeds the result's factors. */
static seq_t A036670_mc(seq_t c, int j) {
    seq_t t[5];
    int k, p, need, q;
    static const int primes[3] = {2, 3, 5};
    if (j == 0) return 1;
    for (k = 0; k < j; k++) t[k] = c + (seq_t)k;
    for (q = 0; q < 3; q++) {
        p = primes[q];
        need = 0;
        for (k = 2; k <= j; k++) {
            int v = k;
            while (v % p == 0) { need++; v /= p; }
        }
        while (need > 0) {
            int found = 0;
            for (k = 0; k < j; k++) {
                if (t[k] != 0 && t[k] % (seq_t)p == 0) {
                    t[k] /= (seq_t)p;
                    found = 1;
                    break;
                }
            }
            if (!found) break;
            need--;
        }
    }
    {
        seq_t r = 1;
        for (k = 0; k < j; k++) r *= t[k];
        return r;
    }
}

static seq_t *A036670_res = NULL;
static idx_t A036670_cnt = 0;

static void A036670_build(idx_t N) {
    idx_t len = N + 1;
    seq_t *g[6];
    seq_t mc[6];
    int k, j;
    for (k = 0; k <= 5; k++) g[k] = mem_new(seq_t, len);
    g[0][0] = 1;
    for (idx_t i = 1; i <= N; i++) {
        seq_t c = A000598_a(i);
        for (j = 0; j <= 5; j++) mc[j] = A036670_mc(c, j);
        for (k = 5; k >= 1; k--) {
            for (idx_t d = N; d >= i; d--) {
                seq_t s = 0;
                for (j = 1; j <= k; j++) {
                    idx_t w = i * (idx_t)j;
                    if (w > d) break;
                    s += mc[j] * g[k - j][d - w];
                }
                g[k][d] += s;
                if (d == i) break;
            }
        }
    }
    if (A036670_res) mem_free(A036670_res);
    A036670_res = mem_new(seq_t, len);
    for (idx_t d = 0; d <= N; d++) A036670_res[d] = g[5][d];
    A036670_cnt = len;
    for (k = 0; k <= 5; k++) mem_free(g[k]);
}

seq_t a(idx_t n) {
    if (n < 6) return 0;
    idx_t N = n - 1;
    if (N >= A036670_cnt) {
        idx_t M = A036670_cnt * 2;
        if (M < N + 1) M = N + 1;
        if (M < 32) M = 32;
        A036670_build(M - 1);
    }
    return A036670_res[N];
}
