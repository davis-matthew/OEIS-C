/*
 * A169935  Numbers n such that for some k>0, n*k=1 in the arithmetic defined
 *          in A169918.
 * https://oeis.org/A169935
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search, not a closed form. n is a term when some k with at most
 *            2 digits gives n*k = 1, where digit "+" is (x*y) mod 10 and
 *            digit "*" is (x+y) mod 10 (A169918). With digits d_0..d_{L-1} of
 *            n and D = d_{L-1}: k = k0 needs d_i = d_0 - 1 for every i >= 1,
 *            and d_0 != 1; k = 10*k1 + k0 needs (d_t - d_...
 * Range:     u8 n <= 53, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t *A169935_list = NULL;
static size_t A169935_cnt = 0, A169935_cap = 0;
static int A169935_doneL = 0;

static uint64_t *A169935_tmp = NULL;
static size_t A169935_tcnt = 0, A169935_tcap = 0;

static void A169935_tpush(uint64_t v) {
    if (A169935_tcnt == A169935_tcap) {
        size_t nc = A169935_tcap ? A169935_tcap * 2 : 256;
        A169935_tmp = (uint64_t *)realloc(A169935_tmp, nc * sizeof(uint64_t));
        A169935_tcap = nc;
    }
    A169935_tmp[A169935_tcnt++] = v;
}

static int A169935_cmp(const void *x, const void *y) {
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static int A169935_dg[24];
static int A169935_L, A169935_D, A169935_d0;

static int A169935_cond(int t) {
    int x = (A169935_dg[t] - A169935_d0 + 11) % 10;
    int y = (A169935_dg[t - 1] - A169935_D + 10) % 10;
    return (x * y) % 10 == 0;
}

static uint64_t A169935_value(void) {
    uint64_t v = 0;
    for (int i = A169935_L - 1; i >= 0; i--) v = v * 10 + (uint64_t)A169935_dg[i];
    return v;
}

/* choose digit dg[t-1] (t >= 2), then recurse; at t == 1 check final pair */
static void A169935_rec(int t) {
    if (t == 1) {
        if (A169935_cond(1)) A169935_tpush(A169935_value());
        return;
    }
    for (int c = 0; c < 10; c++) {
        A169935_dg[t - 1] = c;
        if (A169935_cond(t)) A169935_rec(t - 1);
    }
}

static void A169935_build(int L) {
    A169935_tcnt = 0;
    A169935_L = L;
    if (L == 1) {
        for (int d = 1; d <= 9; d++) A169935_tpush((uint64_t)d);
    } else {
        /* one-digit k */
        for (int d0 = 0; d0 < 10; d0++) {
            if (d0 == 1) continue;
            int c = (d0 + 9) % 10;
            A169935_dg[0] = d0;
            for (int i = 1; i < L; i++) A169935_dg[i] = c;
            A169935_tpush(A169935_value());
        }
        /* two-digit k */
        for (int D = 1; D <= 9; D++) {
            for (int d0 = 0; d0 < 10; d0++) {
                A169935_D = D;
                A169935_d0 = d0;
                A169935_dg[L - 1] = D;
                A169935_dg[0] = d0;
                if (L == 2) {
                    if (A169935_cond(1)) A169935_tpush(A169935_value());
                } else {
                    A169935_rec(L - 1);
                }
            }
        }
    }
    qsort(A169935_tmp, A169935_tcnt, sizeof(uint64_t), A169935_cmp);
    for (size_t i = 0; i < A169935_tcnt; i++) {
        if (i > 0 && A169935_tmp[i] == A169935_tmp[i - 1]) continue;
        if (A169935_cnt == A169935_cap) {
            size_t nc = A169935_cap ? A169935_cap * 2 : 256;
            A169935_list = (uint64_t *)realloc(A169935_list, nc * sizeof(uint64_t));
            A169935_cap = nc;
        }
        A169935_list[A169935_cnt++] = A169935_tmp[i];
    }
}

seq_t a(idx_t n) {
    while ((idx_t)A169935_cnt < n && A169935_doneL < 19) {
        A169935_doneL++;
        A169935_build(A169935_doneL);
    }
    if (n == 0 || (idx_t)A169935_cnt < n) return (seq_t)0;
    return (seq_t)A169935_list[n - 1];
}
