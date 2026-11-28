/*
 * A091357  Number of planar partitions of n with exactly 3 rows.
 * https://oeis.org/A091357
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000991(n) - A000990(n), where A000991 has g.f.
 *            (1-x)^2*(1-x^2)/Product_{k>=1}(1-x^k)^3 and A000990 has g.f.
 *            (1-x)/Product_{k>=1}(1-x^k)^2
 * Range:     u8 n <= 11, u16 n <= 23, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

/* ---- A000991 ---- */
static seq_t *A991_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A991_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t *A991_B = NULL;
static idx_t A991_B_cap = 0, A991_B_have = 0;

static void A991_ensure(idx_t N) {
    if (N + 1 > A991_B_cap) {
        idx_t nc = 2 * A991_B_cap;
        if (nc < N + 1) nc = N + 1;
        if (nc < 64) nc = 64;
        seq_t *nb = A991_alloc_zero(nc);
        for (idx_t i = 0; i < A991_B_have; i++) nb[i] = A991_B[i];
        if (A991_B) A991_release(A991_B, A991_B_cap);
        A991_B = nb;
        A991_B_cap = nc;
    }
    for (idx_t i = A991_B_have; i <= N; i++) {
        if (i == 0) { A991_B[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t m = 1; m * (m + 1) / 2 <= i; m++) {
            idx_t t = m * (m + 1) / 2;
            seq_t term = (seq_t)(2 * m + 1) * A991_B[i - t];
            if (m & 1) pos += term; else neg += term;
        }
        A991_B[i] = pos - neg;
    }
    if (N + 1 > A991_B_have) A991_B_have = N + 1;
}

static seq_t A000991_a(idx_t n) {
    A991_ensure(n);
    seq_t pos = A991_B[n];
    seq_t neg = 0;
    if (n >= 1) neg += (seq_t)2 * A991_B[n - 1];
    if (n >= 3) pos += (seq_t)2 * A991_B[n - 3];
    if (n >= 4) neg += A991_B[n - 4];
    return pos - neg;
}

/* ---- A000990 ---- */
static seq_t *A990_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A990_Q = NULL;
static seq_t *A990_R = NULL;
static idx_t A990_cnt = 0;
static idx_t A990_cap = 0;

static void A990_ensure(idx_t n) {
    idx_t m;
    if (n < A990_cnt) return;
    if (n + 1 > A990_cap) {
        idx_t nc = A990_cap ? A990_cap * 2 : 64;
        while (nc < n + 1) nc *= 2;
        A990_Q = A990_grow_zero(A990_Q, A990_cap, nc);
        A990_R = A990_grow_zero(A990_R, A990_cap, nc);
        A990_cap = nc;
    }
    for (m = A990_cnt; m <= n; m++) {
        seq_t pq = 0, nq = 0, pr = 0, nr = 0;
        idx_t k;
        if (m == 0) {
            A990_Q[0] = 1;
            A990_R[0] = 1;
            continue;
        }
        for (k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (g1 > m) break;
            if (k & 1) {
                pq += A990_Q[m - g1];
                pr += A990_R[m - g1];
                if (g2 <= m) {
                    pq += A990_Q[m - g2];
                    pr += A990_R[m - g2];
                }
            } else {
                nq += A990_Q[m - g1];
                nr += A990_R[m - g1];
                if (g2 <= m) {
                    nq += A990_Q[m - g2];
                    nr += A990_R[m - g2];
                }
            }
        }
        A990_Q[m] = pq - nq;
        pr += A990_Q[m];
        A990_R[m] = pr - nr;
    }
    A990_cnt = n + 1;
}

static seq_t A000990_a(idx_t n) {
    if (n == 0) return 1;
    A990_ensure(n);
    return A990_R[n] - A990_R[n - 1];
}

seq_t a(idx_t n) {
    return A000991_a(n) - A000990_a(n);
}
