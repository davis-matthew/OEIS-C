/*
 * A101982  Row sums of triangle A101980, which is the matrix logarithm of
 *          A008459 (squared entries of Pascal's triangle).
 * https://oeis.org/A101982
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} A101981(n-k)*C(n,k)^2, where A101981(0)=0,
 *            A101981(1)=1, A101981(m) = 1 - Sum_{j=1..m-1}
 *            C(m,j)*C(m-1,j-1)*A101981(j) for m >= 2
 * Range:     i8 n <= 5, i16 n <= 7, i32 n <= 10, i64 n <= 14, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A101982_B = NULL;
static idx_t A101982_size = 0;   /* entries computed: B[0..size-1] */
static idx_t A101982_cap = 0;

static void A101982_ensure(idx_t n)
{
    if (n < A101982_size) return;
    if (n + 1 > A101982_cap) {
        idx_t nc = (A101982_cap == 0) ? 16 : A101982_cap;
        while (nc < n + 1) nc *= 2;
        seq_t *nb = mem_new(seq_t, (size_t)nc);
        for (idx_t i = 0; i < A101982_size; i++) nb[i] = A101982_B[i];
        if (A101982_B) mem_free(A101982_B);
        A101982_B = nb;
        A101982_cap = nc;
    }
    for (idx_t m = A101982_size; m <= n; m++) {
        if (m == 0) { A101982_B[0] = 0; continue; }
        if (m == 1) { A101982_B[1] = 1; continue; }
        seq_t sum = 0;
        seq_t C1 = (seq_t)m;   /* C(m,1) */
        seq_t C2 = 1;          /* C(m-1,0) */
        for (idx_t j = 1; j < m; j++) {
            sum += C1 * C2 * A101982_B[j];
            if (j + 1 < m) {
                C1 = C1 * ((seq_t)m - (seq_t)j) / ((seq_t)j + 1);
                C2 = C2 * ((seq_t)m - (seq_t)j) / (seq_t)j;
            }
        }
        A101982_B[m] = 1 - sum;
    }
    A101982_size = n + 1;
}

seq_t a(idx_t n)
{
    A101982_ensure(n);
    seq_t total = 0;
    seq_t C = 1;   /* C(n,k) */
    for (idx_t k = 0; k <= n; k++) {
        total += A101982_B[n - k] * C * C;
        if (k < n)
            C = C * ((seq_t)n - (seq_t)k) / ((seq_t)k + 1);
    }
    return total;
}
