/*
 * A120770  Partial sums of A120769.
 * https://oeis.org/A120770
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A120769(i), where A120769(0) = 1 and, for n
 *            > 0 with 2^k <= n < 2^(k+1), r = n - 2^k, A120769(n) = (2^k - r)
 *            * A120769(2^k - 1 - r)
 * Range:     u8 n <= 18, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *v = mem_new(seq_t, (size_t)n + 1);
    seq_t sum = (seq_t)1;
    v[0] = (seq_t)1;
    idx_t pw = 1; /* highest power of two <= i */
    for (idx_t i = 1; i <= n; i++)
    {
        if (i >= pw * 2)
            pw *= 2;
        idx_t r = i - pw;
        idx_t m = pw - 1 - r;
        v[i] = (seq_t)(pw - r) * v[m];
        sum += v[i];
    }
    mem_free(v);
    return sum;
}
