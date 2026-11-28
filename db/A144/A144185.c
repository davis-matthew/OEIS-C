/*
 * A144185  Triangle, row sums = a signed, shifted version of A000587, the Rao
 *          Uppuluri-Carpenter numbers.
 * https://oeis.org/A144185
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = (-1)^floor(n/2) * C(n,k) * A000587(k), 0<=k<=n, read by
 *            rows; A000587 e.g.f. exp(1-exp(x))
 * Range:     i8 n <= 38, i16 n <= 64, i32 n <= 64, i64 n <= 64, i128 n <= 64,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 64 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A144185_rao(idx_t k) {
    seq_t *row = mem_new(seq_t, (size_t)k + 2);
    idx_t m, j;
    row[0] = 1;
    for (m = 0; m < k; m++) {
        seq_t carry = 0;
        seq_t old;
        carry -= row[m];
        for (j = 0; j <= m; j++) {
            old = row[j];
            row[j] = carry;
            carry += old;
        }
        row[m + 1] = carry;
    }
    seq_t res = row[0];
    mem_free(row);
    return res;
}

static seq_t A144185_binom(idx_t N, idx_t K) {
    if (K > N) return 0;
    if (K > N - K) K = N - K;
    seq_t res = 1;
    for (idx_t i = 1; i <= K; i++) {
        res = res * (seq_t)(N - K + i);
        res = res / (seq_t)i;
    }
    return res;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    seq_t v = A144185_binom(r, k) * A144185_rao(k);
    if ((r >> 1) & 1) v = -v;
    return v;
}
