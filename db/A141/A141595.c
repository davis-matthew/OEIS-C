/*
 * A141595  Binomial transform of A120070.
 * https://oeis.org/A141595
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*A120070(k+2), where
 *            A120070(k+2) = m^2 - r^2 walks the triangle row by row (m>=2,
 *            1<=r<=m-1); this is OEIS a(n) = Sum binomial(n,k)*A120070(k)
 *            with A120070 indexed from 0 here
 * Range:     u8 n <= 4, u16 n <= 11, u32 n <= 27, u64 n <= 58, u128 n <= 121,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *row = mem_new(seq_t, (size_t)n + 1);
    row[0] = 1;
    for (idx_t i = 1; i <= n; i++) {
        for (idx_t j = i; j >= 1; j--) {
            row[j] = row[j] + row[j - 1];
        }
    }
    seq_t sum = 0;
    seq_t m = 2, r = 1;
    for (idx_t k = 0; k <= n; k++) {
        seq_t t = m * m - r * r;
        sum += row[k] * t;
        r++;
        if (r > m - 1) {
            m++;
            r = 1;
        }
    }
    mem_free(row);
    return sum;
}
