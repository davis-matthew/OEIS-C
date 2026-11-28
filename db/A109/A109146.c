/*
 * A109146  G.f.: square root of theta series of lattice in A004535.
 * https://oeis.org/A109146
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   let A(q) = Sum_{n>=0} A004535(n) q^n; a(n) = [q^n] sqrt(A(q)),
 *            i.e. a(0) = 1, a(n) = (A004535(n) - Sum_{i=1..n-1}
 *            a(i)*a(n-i))/2
 * Range:     i8 n <= 1, i16 n <= 4, i32 n <= 9, i64 n <= 16, i128 n <= 32,
 *            big any n
 * Validated: full, pass, 801 terms through n = 800 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A004535_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A004535_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t *A004535_P_ser = NULL, *A004535_B_ser = NULL;
static idx_t A004535_cap = 0;

static seq_t *A004535_mul_th3(seq_t *s, idx_t L) {
    seq_t *out = A004535_alloc_zero(L);
    for (idx_t i = 0; i < L; i++) {
        seq_t acc = s[i];
        for (idx_t k = 1; 2 * k * k <= i; k++) {
            seq_t t = s[i - 2 * k * k];
            acc += t;
            acc += t;
        }
        out[i] = acc;
    }
    A004535_release(s, L);
    return out;
}

static seq_t *A004535_mul_T(seq_t *s, idx_t L) {
    seq_t *out = A004535_alloc_zero(L);
    for (idx_t i = 0; i < L; i++) {
        seq_t acc = 0;
        for (idx_t k = 0; 2 * k * (k + 1) <= i; k++)
            acc += s[i - 2 * k * (k + 1)];
        out[i] = acc;
    }
    A004535_release(s, L);
    return out;
}

static seq_t *A004535_copy_ser(const seq_t *s, idx_t L) {
    seq_t *out = A004535_alloc_zero(L);
    for (idx_t i = 0; i < L; i++) out[i] = s[i];
    return out;
}

static void A004535_build(idx_t L) {
    seq_t *one = A004535_alloc_zero(L);
    one[0] = 1;
    seq_t *t3_3 = A004535_mul_th3(A004535_mul_th3(A004535_mul_th3(one, L), L), L);
    seq_t *t3_4 = A004535_mul_th3(A004535_copy_ser(t3_3, L), L);
    seq_t *t3_7 = A004535_mul_th3(A004535_mul_th3(A004535_mul_th3(A004535_copy_ser(t3_4, L), L), L), L);
    seq_t *X = t3_3;
    for (int r = 0; r < 4; r++) X = A004535_mul_T(X, L);
    seq_t *Y = t3_4;
    for (int r = 0; r < 3; r++) Y = A004535_mul_T(Y, L);
    seq_t *T7 = A004535_alloc_zero(L);
    T7[0] = 1;
    for (int r = 0; r < 7; r++) T7 = A004535_mul_T(T7, L);

    seq_t *P = A004535_alloc_zero(L);
    seq_t *B = A004535_alloc_zero(L);
    for (idx_t i = 0; i < L; i++) {
        P[i] = t3_7[i];
        B[i] = (seq_t)56 * Y[i];
        if (i >= 2) {
            P[i] += (seq_t)112 * X[i - 2];
            B[i] += (seq_t)128 * T7[i - 2];
        }
    }
    A004535_release(t3_7, L);
    A004535_release(X, L);
    A004535_release(Y, L);
    A004535_release(T7, L);

    if (A004535_P_ser) A004535_release(A004535_P_ser, A004535_cap);
    if (A004535_B_ser) A004535_release(A004535_B_ser, A004535_cap);
    A004535_P_ser = P;
    A004535_B_ser = B;
    A004535_cap = L;
}

static seq_t A004535_a(idx_t n) {
    if (n >= A004535_cap) {
        idx_t L = A004535_cap * 2;
        if (L < n + 1) L = n + 1;
        if (L < 64) L = 64;
        A004535_build(L);
    }
    seq_t res = 0;
    for (idx_t i = 0; i <= n; i++)
        res += A004535_P_ser[i] * A004535_P_ser[n - i];
    if (n >= 3) {
        idx_t m = n - 3;
        for (idx_t i = 0; i <= m; i++)
            res += A004535_B_ser[i] * A004535_B_ser[m - i];
    }
    return res;
}

static seq_t *A109146_b = NULL;
static idx_t A109146_cnt = 0; /* number of valid entries */
static idx_t A109146_alloc = 0;

seq_t a(idx_t n) {
    if (n >= A109146_cnt) {
        if (n + 1 > A109146_alloc) {
            idx_t na = A109146_alloc * 2;
            if (na < n + 1) na = n + 1;
            if (na < 64) na = 64;
            seq_t *nb = A004535_alloc_zero(na);
            for (idx_t i = 0; i < A109146_cnt; i++) nb[i] = A109146_b[i];
            if (A109146_b) A004535_release(A109146_b, A109146_alloc);
            A109146_b = nb;
            A109146_alloc = na;
        }
        for (idx_t m = A109146_cnt; m <= n; m++) {
            if (m == 0) {
                A109146_b[0] = 1;
                continue;
            }
            seq_t s = A004535_a(m);
            for (idx_t i = 1; i < m; i++)
                s -= A109146_b[i] * A109146_b[m - i];
            A109146_b[m] = s / 2;
        }
        A109146_cnt = n + 1;
    }
    return A109146_b[n];
}
