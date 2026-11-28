/*
 * A025071  s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n-k+1), where k = [ n/2 ], s =
 *          A023532, t = (F(2), F(3), F(4), ...).
 * https://oeis.org/A025071
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} s(i)*t(n-i+1), k = floor((n+1)/2), s(i) =
 *            A023532(i), t(j) = F(j+2) (inferred from the listed terms)
 * Range:     u8 n <= 10, u16 n <= 21, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t k = (n + 1) / 2;
    idx_t sz = n + 4;
    seq_t *F = mem_new(seq_t, sz);
    F[0] = 0;
    F[1] = 1;
    for (idx_t j = 2; j < sz; j++) F[j] = F[j - 1] + F[j - 2];

    seq_t sum = 0;
    idx_t m = 1;
    idx_t z = 2; /* next zero of A023532: m*(m+3)/2 */
    for (idx_t i = 1; i <= k; i++) {
        if (i == z) {
            m++;
            z = m * (m + 3) / 2;
            continue;
        }
        sum += F[n - i + 3];
    }
    mem_free(F);
    return sum;
}
