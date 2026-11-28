/*
 * A038059  Number of rooted trees with 3-colored nodes.
 * https://oeis.org/A038059
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, eigen
 * Formula:   a(n) = 3*A006964(n), where A006964(1) = 1 and A006964(m+1) =
 *            (1/m) * Sum_{k=1..m} b(k)*A006964(m+1-k), b(k) = 3*Sum_{d|k}
 *            d*A006964(d)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A006964_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static bool A006964_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static int A006964_acc_term(seq_t *Q, uint64_t *R, uint64_t m, uint64_t x, seq_t y, seq_t z, seq_t M)
{
    seq_t yq = y / m;
    uint64_t yr = (uint64_t)(long long)(y % m);
    uint64_t xy = x * yr;
    seq_t pq, t, zq;
    uint64_t pr, zr, q2;

    if (yq != 0 && yq > M / x) return 1;
    pq = yq * x;
    q2 = xy / m;
    if (pq > M - q2) return 1;
    pq += q2;
    pr = xy % m;

    if (pq != 0 && z > M / pq) return 1;
    t = pq * z;
    if (*Q > M - t) return 1;
    *Q += t;

    zq = z / m;
    zr = (uint64_t)(long long)(z % m);
    if (pr != 0) {
        if (zq > M / pr) return 1;
        t = zq * pr;
        if (*Q > M - t) return 1;
        *Q += t;
    }
    *R += pr * zr;
    if (*R >= m) {
        q2 = *R / m;
        if (*Q > M - q2) return 1;
        *Q += q2;
        *R %= m;
    }
    return 0;
}

static seq_t *A006964_A_ = NULL;
static seq_t *A006964_B_ = NULL;
static idx_t A006964_have = 0;
static idx_t A006964_cap = 0;
static idx_t A006964_limit = 0;

static void A006964_ensure_cap(idx_t need)
{
    if (need < A006964_cap) return;
    idx_t nc = A006964_cap ? A006964_cap : 64;
    while (nc <= need) nc *= 2;
    A006964_A_ = A006964_grow_zero(A006964_A_, A006964_cap, nc);
    A006964_B_ = A006964_grow_zero(A006964_B_, A006964_cap, nc);
    A006964_cap = nc;
}

static seq_t A006964_a(idx_t n)
{
    bool fixed = A006964_is_fixed_width();

    if (n < 1) return 0;
    if (A006964_have == 0) {
        A006964_ensure_cap(2);
        A006964_A_[1] = 1;
        A006964_have = 1;
    }
    if (fixed && A006964_limit != 0 && n >= A006964_limit) return 0;
    if (n <= A006964_have) return A006964_A_[n];

    A006964_ensure_cap(n + 1);

    while (A006964_have < n) {
        idx_t m = A006964_have;
        if (!fixed) {
            seq_t bm = 0, S = 0;
            idx_t d, k;
            for (d = 1; d * d <= m; d++) {
                if (m % d == 0) {
                    idx_t e = m / d;
                    bm += A006964_A_[d] * d;
                    if (e != d) bm += A006964_A_[e] * e;
                }
            }
            A006964_B_[m] = bm * 3;
            for (k = 1; k <= m; k++)
                S += A006964_B_[k] * A006964_A_[m + 1 - k];
            A006964_A_[m + 1] = S / m;
        } else {
            seq_t M = 0;
            seq_t Q = 0;
            uint64_t R = 0;
            int ovf = 0;
            idx_t d, k;
            M--;
            for (d = 1; d <= m && !ovf; d++) {
                for (k = d; k <= m; k += d) {
                    if (A006964_acc_term(&Q, &R, (uint64_t)m, (uint64_t)3 * d, A006964_A_[d], A006964_A_[m + 1 - k], M)) {
                        ovf = 1;
                        break;
                    }
                }
            }
            if (ovf) {
                A006964_limit = m + 1;
                if (n >= A006964_limit) return 0;
                break;
            }
            A006964_A_[m + 1] = Q;
        }
        A006964_have = m + 1;
    }
    return A006964_A_[n];
}

seq_t a(idx_t n)
{
    seq_t v = A006964_a(n);
    if (A006964_is_fixed_width()) {
        seq_t M = 0;
        M--;
        if (v > M / 3) return 0;
    }
    return v * 3;
}
