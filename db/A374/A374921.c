/*
 * A374921  Irregular triangle read by rows: T(n,k), n >= 0, k >= 1, in which
 *          if n is even then row n lists the first A008619(n) even indexed
 *          terms of A027336 otherwise if n is odd then row n lists the first
 *          A008619(n) odd indexed terms of A027336.
 * https://oeis.org/A374921
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = A027336(2*(k-1) + (n mod 2)), k = 1..A008619(n) =
 *            floor(n/2)+1; A027336(0)=A027336(1)=1, A027336(m) = p(m) -
 *            p(m-2) for m >= 2, where p is the partition function. a(n) is
 *            the n-th entry of the triangle read by rows
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 89 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t A027336_a(idx_t n)
{
    if (n < 2)
        return (seq_t)1;
    size_t sz = (size_t)n + 1;
    seq_t *p = mem_new(seq_t, sz);
    p[0] = (seq_t)1;
    for (size_t i = 1; i <= (size_t)n; ++i)
        for (size_t j = i; j <= (size_t)n; ++j)
            p[j] += p[j - i];
    seq_t r = p[n] - p[n - 2];
    mem_free(p);
    return r;
}

seq_t a(idx_t n)
{
    idx_t row = 0;
    for (;;) {
        idx_t cnt = row / 2 + 1;
        if (n < cnt)
            break;
        n -= cnt;
        ++row;
    }
    idx_t m = 2 * n + (row & 1);
    return A027336_a(m);
}
