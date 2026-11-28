/*
 * A195133  Partial sums of A194577.
 * https://oeis.org/A195133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = Sum_{k=1..n} A194577(k), where A194577(1)=1 and
 *            A194577(m) = Sum_{k=1..m-1} A194577(k)*(-1)^floor(m/k) for m>=2
 *            (computed with prefix sums over blocks of equal floor(m/k))
 * Range:     i8 n <= 47, i16 n <= 1151, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *S_vals = NULL;   /* S_vals[m] = partial sum through m */
static idx_t S_max = 0;

static void
A195133_ensure(idx_t n)
{
    if (n <= S_max)
        return;
    size_t cap = (size_t)n + 1;
    seq_t *nv = mem_resize(seq_t, S_vals, cap);
    if (!nv)
        abort();
    S_vals = nv;
    if (S_max == 0) {
        S_vals[0] = (seq_t)0;
        S_vals[1] = (seq_t)1;
        S_max = 1;
    }
    for (idx_t m = S_max + 1; m <= n; ++m) {
        seq_t sum = (seq_t)0;
        idx_t k = 1;
        while (k < m) {
            idx_t q = m / k;
            idx_t hi = m / q;
            if (hi > m - 1)
                hi = m - 1;
            seq_t blk = S_vals[hi] - S_vals[k - 1];
            if (q & 1)
                sum -= blk;
            else
                sum += blk;
            k = hi + 1;
        }
        S_vals[m] = S_vals[m - 1] + sum;
    }
    S_max = n;
}

seq_t
a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    A195133_ensure(n);
    return S_vals[n];
}
