/*
 * A194588  a(n) = A189912(n-1)-a(n-1) for n>0, a(0) = 1; extended Riordan
 *          numbers.
 * https://oeis.org/A194588
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A189912(n-1) - a(n-1), a(0) = 1, where A189912(m) =
 *            Sum_{k=0..m} binomial(m,k)*C(k), C(2j) = Catalan(j), C(2j+1) =
 *            binomial(2j+1,j)
 * Range:     u8 n <= 7, u16 n <= 13, u32 n <= 23, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;

    idx_t N = n;
    seq_t *C = mem_new(seq_t, (size_t)N + 1);
    seq_t *row = mem_new(seq_t, (size_t)N + 1);

    for (idx_t k = 0; k < N; ++k) {
        idx_t h = k / 2;
        seq_t cb = (seq_t)1;
        for (idx_t i = 1; i <= h; ++i)
            cb = cb * (seq_t)(k - h + i) / (seq_t)i;
        if (k & 1)
            C[k] = cb;
        else
            C[k] = cb / (seq_t)(h + 1);
    }

    seq_t prev = (seq_t)1;
    row[0] = (seq_t)1;
    for (idx_t j = 0; j < N; ++j) {
        if (j > 0) {
            for (idx_t i = j; i >= 1; --i)
                row[i] = row[i] + row[i - 1];
        }
        seq_t s = (seq_t)0;
        for (idx_t k = 0; k <= j; ++k)
            s += row[k] * C[k];
        prev = s - prev;
    }

    mem_free(C);
    mem_free(row);
    return prev;
}
