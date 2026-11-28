/*
 * A053205  Row sums of A053201.
 * https://oeis.org/A053205
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{k=1..n-1} (C(n,k) mod n); computed with Pascal's
 *            triangle reduced mod n
 * Range:     u8 n <= 41, u16 n <= 509, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t *row = (idx_t*)calloc((size_t)n + 1, sizeof(idx_t));
    row[0] = 1 % n;
    for (idx_t r = 1; r <= n; ++r) {
        for (idx_t k = r; k >= 1; --k) {
            idx_t v = row[k] + row[k-1];
            if (v >= n) v -= n;
            row[k] = v;
        }
    }
    seq_t s = 0;
    for (idx_t k = 1; k < n; ++k) s += (seq_t)row[k];
    free(row);
    return s;
}
