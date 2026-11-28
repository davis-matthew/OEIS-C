/*
 * A049100  a(n) = Euler phi function applied 4 times to n.
 * https://oeis.org/A049100
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = phi(phi(phi(phi(n))))
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-20)
 * Helpers:   totient_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_seq.h"

seq_t a(idx_t n)
{
    seq_t x = (seq_t)n;
    x = totient_seq(x);
    x = totient_seq(x);
    x = totient_seq(x);
    x = totient_seq(x);
    return x;
}
