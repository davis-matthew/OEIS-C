/*
 * A053424  Fixed point to which iterates of F(n) in A053423 converge.
 * https://oeis.org/A053424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = fixed point of iterating F(t) =
 *            floor(floor(t*sqrt(t))/floor(sqrt(t))) starting from n
 *            (A053423); computed by direct iteration
 * Range:     u8 n <= 5, u16 n <= 20, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    seq_t cur = (seq_t)n;
    while (1) {
        seq_t s = isqrt_seq(cur);
        seq_t c = isqrt_seq(cur * cur * cur);
        seq_t next = c / s;
        if (next == cur)
            break;
        cur = next;
    }
    return cur;
}
