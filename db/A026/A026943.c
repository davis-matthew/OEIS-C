/*
 * A026943  a(n) = Sum_{k=0..n} (k+1) * T(n, k), with T given by A026300.
 * https://oeis.org/A026943
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} (k+1)*T(n,k), T = Motzkin triangle A026300:
 *            T(0,0)=1; T(n,k) = T(n-1,k-2)+T(n-1,k-1)+T(n-1,k) (out-of-range
 *            terms 0), n>=1
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 19, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *row = mem_new(seq_t, N + 1);
    row[0] = 1;
    for (size_t r = 1; r <= N; ++r) {
        for (size_t k = r; k >= 1; --k) {
            seq_t s = row[k] + row[k - 1];
            if (k >= 2) s += row[k - 2];
            row[k] = s;
        }
    }
    seq_t total = 0;
    for (size_t k = 0; k <= N; ++k) {
        total += ((seq_t)k + 1) * row[k];
    }
    mem_free(row);
    return total;
}
