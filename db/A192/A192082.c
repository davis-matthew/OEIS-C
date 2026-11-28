/*
 * A192082  Let f(n) = A038554(n) + delta(n,1), where delta is the Kronecker
 *          symbol. Then a(n) is the fixed point that arises from iterating f
 *          (a(n) = 0 or 1).
 * https://oeis.org/A192082
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = fixed point (0 or 1) of iterating f(m) = A038554(m) +
 *            [m==1], where A038554(m) = (m XOR (m>>1)) with the top bit
 *            removed; a(0)=0, a(1)=1
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned A038554_ilog2(uint64_t v)
{
    unsigned k = 0;
    while (v >>= 1)
        k++;
    return k;
}

static uint64_t A038554_a(uint64_t n)
{
    if (n <= 1)
        return 0;
    unsigned k = A038554_ilog2(n);
    uint64_t mask = (((uint64_t)1) << k) - 1;
    return (n ^ (n >> 1)) & mask;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    while (m > 1)
        m = A038554_a(m);
    return (seq_t)m;
}
