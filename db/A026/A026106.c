/*
 * A026106  Number of polyhexes of class PF2 (with one catafusene annealated
 *          to pyrene).
 * https://oeis.org/A026106
 *
 * Offset:    5    (a(5) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (3*A002212(n-4) + A007317(floor((n-3)/2)))/2 for n >= 5,
 *            with A002212(0)=1, A002212(1)=1 and A007317(1)=1, A007317(2)=2
 * Range:     u8 n <= 9, u16 n <= 13, u32 n <= 20, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

/* ---- A002212 ---- */
static int A002212_fixed(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 300; i++) x = x * 2;
    return x == 0;
}

static seq_t *A002212_grow(seq_t *old, idx_t oldlen, idx_t newcap) {
    seq_t *p = mem_new(seq_t, (size_t)newcap);
    idx_t i;
    for (i = 0; i < newcap; i++) p[i] = 0;
    for (i = 0; i < oldlen; i++) p[i] = old[i];
    if (old) mem_free(old);
    return p;
}

static seq_t *A002212_A = NULL;
static seq_t *A002212_C = NULL;
static idx_t A002212_len = 0;
static idx_t A002212_cap = 0;
static int A002212_mode = -1;

static seq_t A002212_a(idx_t n) {
    if (n < 2) return 1;
    if (A002212_mode < 0) A002212_mode = A002212_fixed();

    if (n >= A002212_cap) {
        idx_t nc = 2 * A002212_cap;
        if (nc < n + 1) nc = n + 1;
        if (nc < 32) nc = 32;
        A002212_A = A002212_grow(A002212_A, A002212_len, nc);
        A002212_C = A002212_grow(A002212_C, A002212_len, nc);
        A002212_cap = nc;
    }

    while (A002212_len <= n) {
        idx_t i = A002212_len;
        if (i < 2) {
            A002212_A[i] = 1;
        } else if (A002212_mode) {
            A002212_A[i] = A002212_A[i - 1] + A002212_C[i - 1];
        } else {
            seq_t t1 = (seq_t)3 * ((seq_t)2 * (seq_t)i - 1) * A002212_A[i - 1];
            seq_t t2 = (seq_t)5 * ((seq_t)i - 2) * A002212_A[i - 2];
            A002212_A[i] = (t1 - t2) / ((seq_t)i + 1);
        }
        if (A002212_mode) {
            seq_t s = 0;
            idx_t k;
            for (k = 0; k <= i; k++) s += A002212_A[k] * A002212_A[i - k];
            A002212_C[i] = s;
        }
        A002212_len++;
    }
    return A002212_A[n];
}

/* ---- A007317 ---- */
static int A007317_is_big(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 130; i++) x = x * 2;
    return !(x == 0);
}

static seq_t A007317_a(idx_t n) {
    if (n == 1) return (seq_t)1;
    if (n == 2) return (seq_t)2;
    if (A007317_is_big()) {
        seq_t x = 1, y = 2;
        idx_t m;
        for (m = 1; m + 2 <= n; m++) {
            seq_t z = ((seq_t)(6 * m + 4) * y - (seq_t)(5 * m) * x) / (seq_t)(m + 2);
            x = y;
            y = z;
        }
        return y;
    } else {
        seq_t *v = mem_new(seq_t, (size_t)(n + 1));
        seq_t r;
        idx_t m, i;
        v[1] = 1;
        for (m = 2; m <= n; m++) {
            seq_t s = 0;
            for (i = 1; 2 * i < m; i++) s += v[i] * v[m - i];
            s = s + s;
            if (m % 2 == 0) s += v[m / 2] * v[m / 2];
            v[m] = s + 1;
        }
        r = v[n];
        mem_free(v);
        return r;
    }
}

seq_t a(idx_t n) {
    idx_t m = n - 4;
    seq_t x = A002212_a(m);
    seq_t y = A007317_a((m + 1) / 2);
    /* (3x + y)/2 = x + (x+y)/2, computed without overflowing intermediates */
    seq_t one = 1;
    seq_t half = x / 2 + y / 2 + ((x & one) + (y & one)) / 2;
    return x + half;
}
