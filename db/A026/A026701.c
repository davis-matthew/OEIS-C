/*
 * A026701  Sum{T(i,j)}, 0<=i<=n, 0<=j<=n, T given by A026692.
 * https://oeis.org/A026701
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), T = A026692 (rows from
 *            0): T(i,0)=T(i,i)=1; for 1<=k<=i-1,
 *            T(i,k)=T(i-1,k-1)+T(i-1,k)+[k or i-k in
 *            {2,4,..,2*floor(i/4)}]*T(i-2,k-1); a(0)=1
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 27, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 29 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *p2 = mem_new(seq_t, N + 2U);
    seq_t *p1 = mem_new(seq_t, N + 2U);
    seq_t *cu = mem_new(seq_t, N + 2U);
    seq_t total = (seq_t)0;

    for (size_t r = 0; r <= N; ++r) {
        cu[0] = (seq_t)1;
        cu[r] = (seq_t)1;
        if (r >= 2U) {
            size_t limit = r / 4U;
            for (size_t k = 1U; k < r; ++k) {
                seq_t v = p1[k - 1U] + p1[k];
                bool inc = false;
                if ((k & 1U) == 0U && k / 2U >= 1U && k / 2U <= limit)
                    inc = true;
                size_t m = r - k;
                if ((m & 1U) == 0U && m / 2U >= 1U && m / 2U <= limit)
                    inc = true;
                if (inc)
                    v = v + p2[k - 1U];
                cu[k] = v;
            }
        }
        for (size_t k = 0; k <= r; ++k)
            total += cu[k];
        seq_t *t = p2;
        p2 = p1;
        p1 = cu;
        cu = t;
    }

    mem_free(p2);
    mem_free(p1);
    mem_free(cu);
    return total;
}
