/*
 * A176074  Partial sums of A006343.
 * https://oeis.org/A176074
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i=0..n} A006343(i), where A006343 is the O.g.f. A(x)
 *            = T(x)/x with T = x*(1 + T^2*C(T)), C(T) = 1 + T*C(T)^2
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 19, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A006343_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static bool A006343_seq_is_fixed_width(void)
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

static seq_t A006343_mulw(seq_t x, seq_t y) { return (seq_t)(x * 1u * y); }

static seq_t *A006343_ST = NULL, *A006343_SD = NULL, *A006343_ST2 = NULL, *A006343_SD2 = NULL;
static idx_t A006343_fcap = 0, A006343_fcnt = 0;

static seq_t A006343_a_series(idx_t n) {
    idx_t need = n + 2, k, i;
    if (need > A006343_fcap) {
        idx_t nc = A006343_fcap * 2 > need ? A006343_fcap * 2 : need;
        A006343_ST = A006343_grow_zero(A006343_ST, A006343_fcap, nc);
        A006343_SD = A006343_grow_zero(A006343_SD, A006343_fcap, nc);
        A006343_ST2 = A006343_grow_zero(A006343_ST2, A006343_fcap, nc);
        A006343_SD2 = A006343_grow_zero(A006343_SD2, A006343_fcap, nc);
        A006343_fcap = nc;
    }
    for (k = A006343_fcnt; k < need; k++) {
        seq_t s = 0;
        for (i = 1; i < k; i++) s += A006343_mulw(A006343_ST[i], A006343_ST[k - i]);
        A006343_ST2[k] = s;
        if (k == 0) {
            A006343_ST[0] = 0;
        } else {
            seq_t p = 0;
            for (i = 0; i < k; i++) p += A006343_mulw(A006343_ST2[i], A006343_SD[k - 1 - i]);
            if (k == 1) p += 1;
            A006343_ST[k] = p;
        }
        {
            seq_t q = 0;
            for (i = 1; i <= k; i++) q += A006343_mulw(A006343_ST[i], A006343_SD2[k - i]);
            if (k == 0) q += 1;
            A006343_SD[k] = q;
        }
        s = 0;
        for (i = 0; i <= k; i++) s += A006343_mulw(A006343_SD[i], A006343_SD[k - i]);
        A006343_SD2[k] = s;
    }
    if (need > A006343_fcnt) A006343_fcnt = need;
    return A006343_ST[n + 1];
}

static seq_t *A006343_RC = NULL;
static idx_t A006343_rcap = 0, A006343_rcnt = 0;

static seq_t A006343_a_rec(idx_t n) {
    idx_t i;
    if (n + 1 > A006343_rcap) {
        idx_t nc = A006343_rcap * 2 > n + 1 ? A006343_rcap * 2 : n + 1;
        if (nc < 8) nc = 8;
        A006343_RC = A006343_grow_zero(A006343_RC, A006343_rcap, nc);
        A006343_rcap = nc;
    }
    if (A006343_rcnt == 0) {
        A006343_RC[0] = 1; A006343_RC[1] = 0; A006343_RC[2] = 1; A006343_RC[3] = 1; A006343_RC[4] = 4;
        A006343_rcnt = 5;
    }
    for (i = A006343_rcnt; i <= n; i++) {
        seq_t m = (seq_t)i;
        seq_t pos = (11 * m * m - 2 * m - 45) * A006343_RC[i - 1]
                  + (29 * m * m - 125 * m + 78) * A006343_RC[i - 3]
                  + (61 * m - 106) * (m - 3) * A006343_RC[i - 4];
        seq_t neg = (37 * m + 29) * (m - 3) * A006343_RC[i - 2]
                  + 155 * (m - 3) * (m - 4) * A006343_RC[i - 5];
        A006343_RC[i] = (pos - neg) / ((m + 3) * (m - 1));
    }
    if (n + 1 > A006343_rcnt) A006343_rcnt = n + 1;
    return A006343_RC[n];
}

static seq_t A006343_a(idx_t n) {
    if (A006343_seq_is_fixed_width()) return A006343_a_series(n);
    return A006343_a_rec(n);
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t i;
    for (i = 0; i <= n; i++) s += A006343_a(i);
    return s;
}
