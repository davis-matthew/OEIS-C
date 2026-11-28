/*
 * A086194  Number of unrooted steric quartic trees with n (unlabeled) nodes
 *          and possessing a centroid; number of n carbon alkanes C(n)H(2n +2)
 *          with a centroid when stereoisomers are regarded as different.
 * https://oeis.org/A086194
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   with r(x) = A000625 g.f. truncated after x^m, m=floor((n-1)/2),
 *            a(n) = [x^(n-1)] (r(x)^4 + 8*r(x^3)*r(x) + 3*r(x^2)^2)/12
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 24, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 30 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A000625_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A000625_grow_arr(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *r = mem_new(seq_t, newlen);
    idx_t i;
    for (i = 0; i < oldlen; i++) r[i] = old[i];
    if (old) mem_free(old);
    return r;
}

static seq_t *A000625_A_ = NULL, *A000625_S2_ = NULL, *A000625_S3_ = NULL;
static idx_t A000625_cap_ = 0, A000625_cnt_ = 0;
static int A000625_fixed_ = -1;
static seq_t A000625_inv3_;

static void A000625_init_mode(void) {
    seq_t t = 1;
    int i;
    for (i = 0; i < 200; i++) t *= 2;
    A000625_fixed_ = (t == 0) ? 1 : 0;
    if (A000625_fixed_) {
        seq_t v = 3;
        for (i = 0; i < 8; i++) {
            seq_t p = v * 3;
            seq_t c = 2;
            c -= p;
            v = v * c;
        }
        A000625_inv3_ = v;
    } else {
        A000625_inv3_ = 0;
    }
}

static seq_t A000625_a(idx_t n) {
    if (A000625_fixed_ < 0) A000625_init_mode();
    if (n >= A000625_cap_) {
        idx_t nc = n + 1 + (n + 1) / 2 + 16;
        if (A000625_A_ == NULL) {
            A000625_A_ = A000625_alloc_zero(nc);
            A000625_S2_ = A000625_alloc_zero(nc);
            A000625_S3_ = A000625_alloc_zero(nc);
        } else {
            A000625_A_ = A000625_grow_arr(A000625_A_, A000625_cap_, nc);
            A000625_S2_ = A000625_grow_arr(A000625_S2_, A000625_cap_, nc);
            A000625_S3_ = A000625_grow_arr(A000625_S3_, A000625_cap_, nc);
        }
        A000625_cap_ = nc;
    }
    while (A000625_cnt_ <= n) {
        idx_t m = A000625_cnt_;
        idx_t i;
        if (m == 0) {
            A000625_A_[0] = 1;
        } else {
            seq_t num = A000625_S3_[m - 1];
            if ((m - 1) % 3 == 0) num += 2 * A000625_A_[(m - 1) / 3];
            if (A000625_fixed_) A000625_A_[m] = num * A000625_inv3_;
            else A000625_A_[m] = num / 3;
        }
        {
            seq_t s = 0;
            for (i = 0; 2 * i < m; i++) s += A000625_A_[i] * A000625_A_[m - i];
            s *= 2;
            if (m % 2 == 0) s += A000625_A_[m / 2] * A000625_A_[m / 2];
            A000625_S2_[m] = s;
        }
        {
            seq_t s = 0;
            for (i = 0; i <= m; i++) s += A000625_A_[i] * A000625_S2_[m - i];
            A000625_S3_[m] = s;
        }
        A000625_cnt_++;
    }
    return A000625_A_[n];
}

seq_t a(idx_t n) {
    long long k = (long long)(n - 1);
    long long m = k / 2;
    long long i, j;
    seq_t *r = mem_new(seq_t, (size_t)(m + 1));
    seq_t *p2 = mem_new(seq_t, (size_t)(2 * m + 1));
    for (i = 0; i <= m; i++) r[i] = A000625_a((idx_t)i);
    for (i = 0; i <= 2 * m; i++) p2[i] = 0;
    for (i = 0; i <= m; i++)
        for (j = 0; j <= m; j++) p2[i + j] += r[i] * r[j];
    seq_t t1 = 0, t2 = 0, t3 = 0;
    for (i = 0; i <= 2 * m; i++) {
        j = k - i;
        if (j >= 0 && j <= 2 * m) t1 += p2[i] * p2[j];
    }
    for (j = 0; j <= m; j++) {
        long long e = k - 3 * j;
        if (e >= 0 && e <= m) t2 += r[j] * r[e];
    }
    if (k % 2 == 0) {
        long long h = k / 2;
        for (i = 0; i <= m; i++) {
            j = h - i;
            if (j >= 0 && j <= m) t3 += r[i] * r[j];
        }
    }
    seq_t num = t1 + 8 * t2 + 3 * t3;
    mem_free(r);
    mem_free(p2);
    return num / 12;
}
