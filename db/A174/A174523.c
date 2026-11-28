/*
 * A174523  Triangle T(n,1) = A117989(n+1) in the first column and recursively
 *          T(n,k) = 2*T(n-1,k-1).
 * https://oeis.org/A174523
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, tabl
 * Formula:   T(n,1) = A117989(n+1) = 2*A000041(n+1) - A000041(n+2); T(n,k) =
 *            2*T(n-1,k-1), so T(n,k) = 2^(k-1)*T(n-k+1,1); a(m) reads the
 *            triangle by rows
 * Range:     u8 n <= 44, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

/* A117989(j) = 2*p(j) - p(j+1), with p computed by additive DP */
static seq_t A117989_val(idx_t j)
{
    seq_t *p = mem_new(seq_t, (size_t)(j + 2));
    p[0] = 1;
    for (idx_t part = 1; part <= j + 1; ++part)
        for (idx_t t = part; t <= j + 1; ++t)
            p[t] += p[t - part];
    seq_t r = 2 * p[j] - p[j + 1];
    mem_free(p);
    return r;
}

seq_t a(idx_t m)
{
    idx_t n = 1;
    while (n * (n + 1) / 2 < m)
        ++n;
    idx_t k = m - (n - 1) * n / 2;      /* 1..n */
    seq_t r = A117989_val(n - k + 2);
    for (idx_t i = 1; i < k; ++i)
        r *= 2;
    return r;
}
