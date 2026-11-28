/*
 * A124014  a(n) = the sum of the terms in the n-th antidiagonal of A124975.
 * https://oeis.org/A124014
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{i+j=n+1} t(i,j), where t(1,j)=t(i,1)=1 and t(i,j) =
 *            Product_{k=1..i-1} t(k,j) + Product_{k=1..j-1} t(i,k) (A124975)
 * Range:     u8 n <= 6, u16 n <= 7, u32 n <= 8, u64 n <= 9, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    seq_t *colp = mem_new(seq_t, (size_t)(n + 2));
    for (idx_t j = 0; j <= n + 1; ++j) colp[j] = 1;
    seq_t sum = 0;
    for (idx_t i = 1; i <= n; ++i) {
        seq_t rowp = 1;
        for (idx_t j = 1; i + j <= n + 1; ++j) {
            seq_t t;
            if (i == 1 || j == 1) t = 1;
            else t = colp[j] + rowp;
            if (i + j == n + 1) sum += t;
            colp[j] *= t;
            rowp *= t;
        }
    }
    mem_free(colp);
    return sum;
}
