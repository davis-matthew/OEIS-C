/*
 * A291942  Row sums of A291940.
 * https://oeis.org/A291942
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..A003056(n)} T(n,k), where T is A291940: T(n,k)
 *            = T(n-k,k-1) - 2*T(n-k,k) + T(n-k,k+1), T(0,0)=1, T(n,0)=0 for
 *            n>0
 * Range:     i8 n <= 8, i16 n <= 17, i32 n <= 36, i64 n <= 73, i128 n <= 147,
 *            big any n
 * Validated: full, pass, 3842 terms through n = 3841 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A291942_sums = 0;
static size_t A291942_rows = 0;

static void A291942_build(size_t rows)
{
    size_t n, k, s = 0, W;
    size_t *wid = (size_t *)malloc(rows * sizeof(size_t));
    seq_t *tab;
    for (n = 0; n < rows; n++) {
        while ((s + 1) * (s + 2) / 2 <= n) s++;
        wid[n] = s + 1;
    }
    W = s + 3;
    tab = mem_new(seq_t, rows * W);
    if (A291942_sums) mem_free(A291942_sums);
    A291942_sums = mem_new(seq_t, rows);
    tab[0] = (seq_t)1;
    A291942_sums[0] = (seq_t)1;
    for (n = 1; n < rows; n++) {
        seq_t sum = 0;
        for (k = 1; k < wid[n]; k++) {
            size_t r = n - k;
            seq_t v = tab[r * W + k - 1] - 2 * tab[r * W + k] + tab[r * W + k + 1];
            tab[n * W + k] = v;
            sum += v;
        }
        A291942_sums[n] = sum;
    }
    mem_free(tab);
    free(wid);
    A291942_rows = rows;
}

seq_t a(idx_t n)
{
    if ((size_t)n >= A291942_rows) {
        size_t target = (size_t)n + 1;
        if (target < 4000) target = 4000;
        A291942_build(target);
    }
    return A291942_sums[(size_t)n];
}
