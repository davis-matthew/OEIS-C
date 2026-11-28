/*
 * A292781  Triangle read by rows: T(n,k) = T(n-k,k-1) with T(0,0) = 1 and
 *          T(n,0) = -1/n * Sum_{k=1..A003056(n)} (-1)^k * (2*k+1) *
 *          (n+1-A060544(k+1)) * T(n,k).
 * https://oeis.org/A292781
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabf
 * Formula:   T(n,k) = T(n-k,k-1), T(0,0) = 1, T(n,0) = -1/n *
 *            Sum_{k=1..A003056(n)} (-1)^k*(2*k+1)*(n+1-A060544(k+1))*T(n,k);
 *            a(n) is the triangle read by rows (row n has A003056(n)+1
 *            entries)
 * Range:     i8 n <= 2, i16 n <= 13, i32 n <= 139, i64 n <= 9981,
 *            i128 n <= 9981, big any n
 * Validated: full, pass, 9982 terms through n = 9981 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static idx_t tri_m(idx_t n)
{
    idx_t k = 0;
    while ((k + 1) * (k + 2) / 2 <= n) k++;
    return k;
}

seq_t a(idx_t n)
{
    /* locate row and column of flat index n */
    idx_t row = 0, rem = n;
    for (;;) {
        idx_t len = tri_m(row) + 1;
        if (rem < len) break;
        rem -= len;
        row++;
    }
    idx_t col = rem;
    idx_t W = tri_m(row) + 1;
    seq_t *T = mem_new(seq_t, (size_t)((row + 1) * W));
    for (idx_t r = 0; r <= row; r++) {
        seq_t *cur = T + (size_t)(r * W);
        if (r == 0) { cur[0] = 1; continue; }
        idx_t m = tri_m(r);
        seq_t S = 0;
        for (idx_t k = 1; k <= m; k++) {
            cur[k] = T[(size_t)((r - k) * W + (k - 1))];
            seq_t kk = (seq_t)k;
            seq_t pk = (3 * kk + 2) * (3 * kk + 1) / 2;
            seq_t c = (2 * kk + 1) * ((seq_t)r + 1 - pk);
            if (k & 1) S -= c * cur[k];
            else S += c * cur[k];
        }
        cur[0] = -S / (seq_t)r;
    }
    seq_t res = T[(size_t)(row * W + col)];
    mem_free(T);
    return res;
}
