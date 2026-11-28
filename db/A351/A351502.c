/*
 * A351502  Expansion of e.g.f. 1/(1 + log(1 - x)*exp(-x)).
 * https://oeis.org/A351502
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = Sum_{k=1..n} A002741(k) * binomial(n,k) *
 *            a(n-k), where A002741(k) = k! * [x^k] -log(1-x)*exp(-x)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 33,
 *            big any n
 * Validated: full, pass, 444 terms through n = 443 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t m, k;
    seq_t *Lp = mem_new(seq_t, N + 2);
    seq_t *Ln = mem_new(seq_t, N + 2);
    seq_t *A  = mem_new(seq_t, N + 2);
    seq_t *row = mem_new(seq_t, N + 2);
    seq_t dp = 1, dn = 0; /* D(0) = 1 */
    seq_t res;
    /* A002741 split into positive and negative parts: L(k) = Lp[k] - Ln[k] */
    Lp[0] = 0; Ln[0] = 0;
    for (k = 0; k < N; k++) {
        /* L(k+1) = D(k) - L(k) */
        Lp[k + 1] = dp + Ln[k];
        Ln[k + 1] = dn + Lp[k];
        /* D(k+1) = (k+1) D(k) + (-1)^(k+1) */
        {
            seq_t kk = (seq_t)(k + 1);
            dp = kk * dp;
            dn = kk * dn;
            if ((k + 1) & 1) dn += 1; else dp += 1;
        }
    }
    A[0] = 1;
    row[0] = 1;
    for (m = 1; m <= N; m++) {
        seq_t P = 0, Q = 0;
        for (k = m; k >= 1; k--) row[k] = row[k] + row[k - 1];
        for (k = 1; k <= m; k++) {
            seq_t t = row[k] * A[m - k];
            P += Lp[k] * t;
            Q += Ln[k] * t;
        }
        A[m] = P - Q;
    }
    res = A[N];
    mem_free(Lp);
    mem_free(Ln);
    mem_free(A);
    mem_free(row);
    return res;
}
