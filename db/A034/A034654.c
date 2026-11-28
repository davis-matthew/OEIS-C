/*
 * A034654  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 88.
 * https://oeis.org/A034654
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   G.f. = t^44 - 264*t^38*d + 24552*t^32*d^2 - 957792*t^26*d^3 +
 *            14584680*t^20*d^4 - 65159424*t^14*d^5 + 42600096*t^8*d^6 -
 *            149897088*t^2*d^7, t = g.f. of A004016, d = g.f. of A007332;
 *            computed by truncated power series arithmetic
 * Range:     u8 n <= 7, u16 n <= 7, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A034654_res = NULL;
static idx_t A034654_len = 0;

static seq_t *A034654_mul(const seq_t *a, const seq_t *b, idx_t L) {
    seq_t *c = mem_new(seq_t, (size_t)L);
    for (idx_t i = 0; i < L; i++) {
        if (a[i] == 0) continue;
        for (idx_t j = 0; i + j < L; j++) {
            c[i + j] += a[i] * b[j];
        }
    }
    return c;
}

static void A034654_build(idx_t L) {
    idx_t i, j, k;
    /* t */
    seq_t *t = mem_new(seq_t, (size_t)L);
    for (i = 1; i < L; i++) {
        for (j = i; j < L; j += i) {
            if (i % 3 == 1) t[j] += 1;
            else if (i % 3 == 2) t[j] -= 1;
        }
    }
    for (i = 1; i < L; i++) t[i] = t[i] * 6;
    t[0] = 1;
    /* h = P(x)^3 P(x^3)^3 */
    seq_t *h = mem_new(seq_t, (size_t)L);
    for (j = 0; j * (j + 1) / 2 < L; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (k = 0; tj + 3 * (k * (k + 1) / 2) < L; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t v = (seq_t)(long long)(2 * j + 1);
            v *= (seq_t)(long long)(2 * k + 1);
            if ((j + k) & 1) h[m] -= v;
            else h[m] += v;
        }
    }
    seq_t *d = mem_new(seq_t, (size_t)L);
    {
        seq_t *h2 = A034654_mul(h, h, L);
        for (i = 1; i < L; i++) d[i] = h2[i - 1];
        mem_free(h2);
    }
    mem_free(h);
    seq_t *t2 = A034654_mul(t, t, L);
    seq_t *t4 = A034654_mul(t2, t2, L);
    seq_t *u = A034654_mul(t4, t2, L);  /* t^6 */
    mem_free(t4);
    mem_free(t);
    static const unsigned long long mag[8] = {1ULL, 264ULL, 24552ULL, 957792ULL,
        14584680ULL, 65159424ULL, 42600096ULL, 149897088ULL};
    /* R = sum c_k u^(7-k) d^k via Horner */
    seq_t *R = mem_new(seq_t, (size_t)L);
    R[0] = 1;
    seq_t *dk = mem_new(seq_t, (size_t)L);
    dk[0] = 0;
    for (i = 0; i < L; i++) dk[i] = (i == 0) ? (seq_t)0 : (seq_t)0;
    /* dk = d^0 = 1 initially */
    dk[0] = 1;
    for (k = 1; k <= 7; k++) {
        seq_t *nd = A034654_mul(dk, d, L);
        mem_free(dk);
        dk = nd;
        seq_t *Ru = A034654_mul(R, u, L);
        mem_free(R);
        R = Ru;
        seq_t m = (seq_t)mag[k];
        for (i = 0; i < L; i++) {
            if (dk[i] == 0) continue;
            if (k & 1) R[i] -= m * dk[i];
            else R[i] += m * dk[i];
        }
    }
    seq_t *res = A034654_mul(R, t2, L);
    mem_free(R);
    mem_free(dk);
    mem_free(u);
    mem_free(t2);
    mem_free(d);
    if (A034654_res != NULL) mem_free(A034654_res);
    A034654_res = res;
    A034654_len = L;
}

seq_t a(idx_t n) {
    if (n >= A034654_len) {
        idx_t L = n + 1;
        if (L < 32) L = 32;
        if (L < 2 * A034654_len) L = 2 * A034654_len;
        A034654_build(L);
    }
    return A034654_res[n];
}
