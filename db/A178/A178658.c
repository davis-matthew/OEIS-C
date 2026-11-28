/*
 * A178658  Triangle T(n,k) read by rows: the coefficient [x^k] of the series
 *          (1-x)^(2n-1)*Sum_{l>=0} A001263(n+3*l,3*l+1)*x^l, in row n>=1 with
 *          exponents k>=0.
 * https://oeis.org/A178658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = [x^k] (1-x)^(2n-1) * Sum_{l>=0} A(n,3l)*x^l, with
 *            A(n,m) = A001263(n+m,m+1) = C(n+m-1,m)*C(n+m,m)/(m+1); row n has
 *            its degree+1 terms (trailing zeros dropped), read by rows
 * Range:     u8 n <= 10, u16 n <= 25, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   binomial, gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/gcd.h"
#include "../utils/mem.h"

static seq_t A178658_A(idx_t n, idx_t m) {
    seq_t b1 = binomial(n + m - 1, m);
    seq_t b2 = binomial(n + m, m);
    seq_t kk = (seq_t)m + 1;
    seq_t g = gcd(b1, kk);
    b1 = b1 / g;
    kk = kk / g;
    b2 = b2 / kk;
    return b1 * b2;
}

/* Fills c (size 2n-1) with row n; returns the row length. */
static idx_t A178658_row(idx_t n, seq_t *c) {
    idx_t D = 2 * n - 1, k, j, len = 0;
    seq_t *A = mem_new(seq_t, D);
    for (k = 0; k < D; k++) A[(long long)k] = A178658_A(n, 3 * k);
    for (k = 0; k < D; k++) {
        seq_t pos = 0, neg = 0;
        for (j = 0; j <= k; j++) {
            seq_t t = binomial(D, j) * A[(long long)(k - j)];
            if (j & 1) neg += t; else pos += t;
        }
        c[(long long)k] = pos - neg;
        if (c[(long long)k] != 0) len = k + 1;
    }
    mem_free(A);
    return len;
}

seq_t a(idx_t n) {
    idx_t rem = n, r;
    for (r = 1;; r++) {
        seq_t *c = mem_new(seq_t, 2 * r - 1);
        idx_t len = A178658_row(r, c);
        if (rem <= len) {
            seq_t res = c[(long long)(rem - 1)];
            mem_free(c);
            return res;
        }
        rem -= len;
        mem_free(c);
    }
}
