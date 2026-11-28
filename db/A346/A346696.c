/*
 * A346696  a(n) is the least positive k such that A000041(n) divides
 *          A000041(n+k), or 0 if no such k exists.
 * https://oeis.org/A346696
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = least k >= 1 with A000041(n) | A000041(n+k); the
 *            partition numbers are computed modulo M = A000041(n) using
 *            Euler's pentagonal recurrence p(m) = Sum_{k>=1} (-1)^(k+1)
 *            (p(m-k(3k-1)/2) + p(m-k(3k+1)/2)), p(0) = 1
 * Range:     u8 n <= 12, u16 n <= 44, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 56 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static uint64_t A346696_addm(uint64_t x, uint64_t y, uint64_t M)
{
    uint64_t t = M - y;
    if (x >= t) return x - t;
    return x + y;
}

static uint64_t A346696_subm(uint64_t x, uint64_t y, uint64_t M)
{
    if (x >= y) return x - y;
    return M - (y - x);
}

/* Native search: residues of p(m) mod M kept in uint64_t. */
static uint64_t A346696_search_u64(size_t N, uint64_t M, uint64_t *init)
{
    size_t cap = N + 1 + 4096;
    uint64_t *R = (uint64_t *)malloc(cap * sizeof(uint64_t));
    size_t i, k, m;
    int lazy = (M <= ((uint64_t)1 << 32));
    for (i = 0; i <= N; i++) R[i] = init[i] % M;
    m = N;
    for (;;) {
        uint64_t pos = 0, neg = 0, v;
        m++;
        if (m >= cap) {
            size_t ncap = cap * 2;
            uint64_t *R2 = (uint64_t *)realloc(R, ncap * sizeof(uint64_t));
            R = R2;
            cap = ncap;
        }
        if (lazy) {
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos += R[m - g1];
                    if (g2 <= m) pos += R[m - g2];
                } else {
                    neg += R[m - g1];
                    if (g2 <= m) neg += R[m - g2];
                }
            }
            pos %= M;
            neg %= M;
            v = A346696_subm(pos, neg, M);
        } else {
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos = A346696_addm(pos, R[m - g1], M);
                    if (g2 <= m) pos = A346696_addm(pos, R[m - g2], M);
                } else {
                    neg = A346696_addm(neg, R[m - g1], M);
                    if (g2 <= m) neg = A346696_addm(neg, R[m - g2], M);
                }
            }
            v = A346696_subm(pos, neg, M);
        }
        R[m] = v;
        if (v == 0) {
            free(R);
            return (uint64_t)(m - N);
        }
    }
}

static seq_t A346696_addm_seq(seq_t x, seq_t y, seq_t M)
{
    seq_t t = M - y;
    if (x >= t) return x - t;
    return x + y;
}

static seq_t A346696_subm_seq(seq_t x, seq_t y, seq_t M)
{
    if (x >= y) return x - y;
    return M - (y - x);
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t i, k;

    if (N <= 416) {
        /* p(N) fits in uint64_t: work natively. */
        uint64_t *P = (uint64_t *)malloc((N + 1) * sizeof(uint64_t));
        uint64_t M, r;
        P[0] = 1;
        for (i = 1; i <= N; i++) {
            uint64_t pos = 0, neg = 0;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > i) break;
                if (k & 1) {
                    pos += P[i - g1];
                    if (g2 <= i) pos += P[i - g2];
                } else {
                    neg += P[i - g1];
                    if (g2 <= i) neg += P[i - g2];
                }
            }
            P[i] = pos - neg;
        }
        M = P[N];
        r = A346696_search_u64(N, M, P);
        free(P);
        return (seq_t)r;
    }

    /* General fallback with seq_t residues (only for very large n). */
    {
        seq_t *P = mem_new(seq_t, N + 1);
        seq_t M;
        size_t cap, m;
        seq_t *R;
        P[0] = 1;
        for (i = 1; i <= N; i++) {
            seq_t pos = 0, neg = 0;
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > i) break;
                if (k & 1) {
                    pos += P[i - g1];
                    if (g2 <= i) pos += P[i - g2];
                } else {
                    neg += P[i - g1];
                    if (g2 <= i) neg += P[i - g2];
                }
            }
            P[i] = pos - neg;
        }
        M = P[N];
        if (M == 0) {
            mem_free(P);
            return 0;
        }
        cap = N + 1 + 1024;
        R = mem_new(seq_t, cap);
        for (i = 0; i <= N; i++) R[i] = P[i] % M;
        mem_free(P);
        m = N;
        for (;;) {
            seq_t pos = 0, neg = 0, v;
            m++;
            if (m >= cap) {
                size_t ncap = cap * 2;
                seq_t *R2 = mem_new(seq_t, ncap);
                for (i = 0; i < cap; i++) R2[i] = R[i];
                mem_free(R);
                R = R2;
                cap = ncap;
            }
            for (k = 1;; k++) {
                size_t g1 = k * (3 * k - 1) / 2;
                size_t g2 = k * (3 * k + 1) / 2;
                if (g1 > m) break;
                if (k & 1) {
                    pos = A346696_addm_seq(pos, R[m - g1], M);
                    if (g2 <= m) pos = A346696_addm_seq(pos, R[m - g2], M);
                } else {
                    neg = A346696_addm_seq(neg, R[m - g1], M);
                    if (g2 <= m) neg = A346696_addm_seq(neg, R[m - g2], M);
                }
            }
            v = A346696_subm_seq(pos, neg, M);
            R[m] = v;
            if (v == 0) {
                mem_free(R);
                return (seq_t)(m - N);
            }
        }
    }
}
