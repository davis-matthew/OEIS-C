/*
 * A173306  Triangle read by rows, generated from an array of terms in powers
 *          of triangle A173305.
 * https://oeis.org/A173306
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   with D(x) = Product_{m>=1} (1+x^m), f_0 = 1, f_k(x) =
 *            D(x)*f_{k-1}(x^2) (columns of powers of A173305). Row n of the
 *            triangle: T(n,0) = [x^n] f_1, T(n,j) = [x^n](f_{j+1} - f_j) for
 *            j >= 1, with row length bitlength(n) (1 for n = 0). Row sums =
 *            A000041(n)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A173306_value(idx_t r, idx_t j)
{
    size_t N = (size_t)r;
    seq_t *d = mem_new(seq_t, N + 1);
    seq_t *prev = mem_new(seq_t, N + 1);
    seq_t *cur = mem_new(seq_t, N + 1);
    size_t i, m, part, s, k;
    seq_t last = 0, before = 0, res;

    d[0] = 1;
    for (part = 1; part <= N; ++part)
        for (s = N; s >= part; --s)
            d[s] += d[s - part];

    prev[0] = 1;
    for (k = 1; k <= (size_t)j + 1; ++k) {
        for (m = 0; m <= N; ++m) {
            seq_t t = 0;
            for (i = 0; 2 * i <= m; ++i)
                t += d[m - 2 * i] * prev[i];
            cur[m] = t;
        }
        before = last;
        last = cur[N];
        seq_t *tmp = prev; prev = cur; cur = tmp;
    }
    if (j == 0) res = last;
    else res = last - before;
    mem_free(d);
    mem_free(prev);
    mem_free(cur);
    return res;
}

seq_t a(idx_t n)
{
    idx_t cum = 0, r = 0;
    for (;;) {
        idx_t len = 1, t = r;
        if (r > 0) {
            len = 0;
            while (t > 0) { len++; t >>= 1; }
        }
        if (cum + len > n) break;
        cum += len;
        ++r;
    }
    return A173306_value(r, n - cum);
}
