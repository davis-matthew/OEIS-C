/*
 * A024885  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          A023531, t = (F(2), F(3), F(4), ...).
 * https://oeis.org/A024885
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..floor(n/2)} s(i)*F(n-i+2), s(i)=1 if i=m(m+3)/2
 *            for some m>=1 else 0 (A023531), F = Fibonacci; offset 2
 * Range:     u8 n <= 12, u16 n <= 24, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 34 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t len = (size_t)n + 2;
    seq_t *f = mem_new(seq_t, len);
    f[0] = 0;
    f[1] = 1;
    for (size_t j = 2; j < len; j++)
        f[j] = f[j - 1] + f[j - 2];

    idx_t k = n / 2;
    seq_t sum = 0;
    for (idx_t m = 1;; m++) {
        idx_t i = m * (m + 3) / 2;
        if (i > k)
            break;
        sum += f[(size_t)(n - i + 2)];
    }
    mem_free(f);
    return sum;
}
