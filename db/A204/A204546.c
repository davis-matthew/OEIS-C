/*
 * A204546  Permanent of the n-th principal submatrix of A204545.
 * https://oeis.org/A204546
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = permanent of the n X n matrix M(i,j) = 1 if (i+j) mod 4
 *            is 1 or 2, else 0 (A204545 by i+j); a(0)=1. Rows and columns
 *            fall into 4 classes mod 4, so sum over how each row class splits
 *            among its 2 allowed column classes
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 16, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/binomial.h"

static seq_t A204546_fact(int k)
{
    seq_t r = 1;
    for (int i = 2; i <= k; i++) r *= (seq_t)i;
    return r;
}

static seq_t A204546_rec(int r, const int *R, const int *rem)
{
    if (r == 4) {
        for (int c = 0; c < 4; c++) if (rem[c] != 0) return 0;
        return 1;
    }
    int c1 = (5 - r) & 3;
    int c2 = (6 - r) & 3;
    seq_t total = 0;
    for (int k1 = 0; k1 <= R[r]; k1++) {
        int k2 = R[r] - k1;
        if (k1 > rem[c1] || k2 > rem[c2]) continue;
        int nr[4];
        for (int c = 0; c < 4; c++) nr[c] = rem[c];
        nr[c1] -= k1;
        nr[c2] -= k2;
        seq_t sub = A204546_rec(r + 1, R, nr);
        if (sub == 0) continue;
        seq_t term = binomial((idx_t)R[r], (idx_t)k1);
        term *= binomial((idx_t)rem[c1], (idx_t)k1);
        term *= A204546_fact(k1);
        term *= binomial((idx_t)rem[c2], (idx_t)k2);
        term *= A204546_fact(k2);
        term *= sub;
        total += term;
    }
    return total;
}

seq_t a(idx_t n)
{
    int R[4] = {0, 0, 0, 0};
    for (idx_t i = 1; i <= n; i++) R[i & 3]++;
    int rem[4];
    for (int c = 0; c < 4; c++) rem[c] = R[c];
    return A204546_rec(0, R, rem);
}
