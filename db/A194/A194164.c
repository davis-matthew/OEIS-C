/*
 * A194164  Partial sums of A194163.
 * https://oeis.org/A194164
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A194163(m), A194163(m) =
 *            floor(sqrt(3)*m(m+1)/2) - Sum_{k=1..m} floor(k*sqrt(3))
 * Range:     u8 n <= 3, u16 n <= 16, u32 n <= 274, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    seq_t sumfloor = 0;   /* sum_{k<=m} floor(k*sqrt3) */
    seq_t T = 0;          /* m(m+1)/2 */
    seq_t total = 0;
    for (idx_t m = 1; m <= n; ++m) {
        seq_t k = (seq_t)m;
        sumfloor += isqrt_seq(3 * k * k);
        T += k;
        seq_t fT = isqrt_seq(3 * T * T);
        total += fT - sumfloor;
    }
    return total;
}
