/*
 * A188217  Positions of 0 in A188192; complement of A188218.
 * https://oeis.org/A188217
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that floor(k*sqrt(5)) - floor(3*sqrt(5)) -
 *            floor((k-3)*sqrt(5)) = 0 (A188192(k)=0); found by scanning k
 *            upward
 * Range:     u8 n <= 2, u16 n <= 34, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    idx_t count = 0;
    seq_t k = 3;
    for (;; k++)
    {
        seq_t m = k - 3;
        seq_t fk = isqrt_seq((seq_t)5 * k * k);
        seq_t fm = isqrt_seq((seq_t)5 * m * m);
        /* value = fk - 6 - fm, which is 0 or 1 */
        if (fk == fm + 6)
        {
            count++;
            if (count == n)
                return k;
        }
    }
}
