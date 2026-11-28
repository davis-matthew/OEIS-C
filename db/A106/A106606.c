/*
 * A106606  G.f.: 1/Product_{k>0} (1-x^k)^A000669(k+1).
 * https://oeis.org/A106606
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   G.f. 1/Product_{k>0} (1-x^k)^w(k), w(k) = A000669(k+1); Euler
 *            transform computed by multiplying in each factor 1/(1-x^k)^w(k)
 *            in turn
 * Range:     u8 n <= 6, u16 n <= 11, u32 n <= 20, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   gcd_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"
#include "../utils/mem.h"

static seq_t A000669_fixed_compute(idx_t n) {
    seq_t *P = mem_new(seq_t, (size_t)(n + 1));
    seq_t *e = mem_new(seq_t, (size_t)(n + 1));
    idx_t m, k, j;
    seq_t res;
    for (m = 0; m <= n; m++) P[m] = 0;
    P[0] = 1;
    for (k = 1; k < n; k++) {
        seq_t ak = (k == 1) ? (seq_t)1 : P[k];
        idx_t J = n / k;
        e[0] = 1;
        for (j = 1; j <= J; j++) {
            seq_t c = e[j - 1];
            seq_t t = ak + (seq_t)(j - 1);
            unsigned long long jj = (unsigned long long)j;
            unsigned long long g = gcd_u64((unsigned long long)(c % (seq_t)jj), jj);
            c = c / (seq_t)g;
            jj /= g;
            e[j] = c * (t / (seq_t)jj);
        }
        for (m = n; m >= k; m--) {
            seq_t s = P[m];
            for (j = 1; j * k <= m; j++) s += e[j] * P[m - j * k];
            P[m] = s;
            if (m == k) break;
        }
    }
    res = (n == 1) ? (seq_t)1 : P[n];
    mem_free(P);
    mem_free(e);
    return res;
}

static seq_t *A000669_grow_local(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static int A000669_seq_is_wide(void) {
    seq_t x = 1;
    int i;
    for (i = 0; i < 160; i++) x = x * 2;
    return x != 0;
}

static seq_t *A000669_A = NULL, *A000669_B = NULL, *A000669_C = NULL;
static idx_t A000669_have = 0, A000669_cap = 0;

static seq_t A000669_big_compute(idx_t n) {
    idx_t m, k, d;
    if (A000669_have == 0) {
        A000669_cap = 64;
        A000669_A = A000669_grow_local(NULL, 0, A000669_cap);
        A000669_B = A000669_grow_local(NULL, 0, A000669_cap);
        A000669_C = A000669_grow_local(NULL, 0, A000669_cap);
        A000669_A[1] = 1; A000669_B[0] = 1; A000669_B[1] = 1; A000669_C[1] = 1;
        A000669_have = 1;
    }
    if (n < A000669_cap && n <= A000669_have) return A000669_A[n];
    if (n >= A000669_cap) {
        idx_t nc = A000669_cap;
        while (nc <= n) nc *= 2;
        A000669_A = A000669_grow_local(A000669_A, A000669_cap, nc);
        A000669_B = A000669_grow_local(A000669_B, A000669_cap, nc);
        A000669_C = A000669_grow_local(A000669_C, A000669_cap, nc);
        A000669_cap = nc;
    }
    for (m = A000669_have + 1; m <= n; m++) {
        seq_t S = 0, D = 0;
        for (k = 1; k < m; k++) S += A000669_C[k] * A000669_B[m - k];
        for (d = 1; d * d <= m; d++) {
            if (m % d == 0) {
                idx_t q = m / d;
                if (d < m) D += (seq_t)d * A000669_A[d];
                if (q != d && q < m) D += (seq_t)q * A000669_A[q];
            }
        }
        A000669_A[m] = (S + D) / (seq_t)m;
        A000669_B[m] = A000669_A[m] * 2;
        A000669_C[m] = D + (seq_t)m * A000669_A[m];
        A000669_have = m;
    }
    return A000669_A[n];
}

static seq_t A000669_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (A000669_seq_is_wide()) return A000669_big_compute(n);
    if (n > 200) return 0;
    return A000669_fixed_compute(n);
}

seq_t a(idx_t n) {
    if (n == 0) return 1;
    seq_t *w = mem_new(seq_t, (size_t)(n + 1));
    seq_t *P = mem_new(seq_t, (size_t)(n + 1));
    seq_t *e = mem_new(seq_t, (size_t)(n + 1));
    idx_t m, k, j;
    seq_t res;
    for (k = 1; k <= n; k++) w[k] = A000669_a(k + 1);
    for (m = 0; m <= n; m++) P[m] = 0;
    P[0] = 1;
    for (k = 1; k <= n; k++) {
        seq_t ak = w[k];
        idx_t J = n / k;
        e[0] = 1;
        for (j = 1; j <= J; j++) {
            seq_t c = e[j - 1];
            seq_t t = ak + (seq_t)(j - 1);
            unsigned long long jj = (unsigned long long)j;
            unsigned long long g = gcd_u64((unsigned long long)(c % (seq_t)jj), jj);
            c = c / (seq_t)g;
            jj /= g;
            e[j] = c * (t / (seq_t)jj);
        }
        for (m = n; m >= k; m--) {
            seq_t s = P[m];
            for (j = 1; j * k <= m; j++) s += e[j] * P[m - j * k];
            P[m] = s;
            if (m == k) break;
        }
    }
    res = P[n];
    mem_free(w);
    mem_free(P);
    mem_free(e);
    return res;
}
