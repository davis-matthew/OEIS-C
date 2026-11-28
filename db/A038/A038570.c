/*
 * A038570  Second derivative of n.
 * https://oeis.org/A038570
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy, nice, look
 * Formula:   a(n) = A038554(A038554(n)), where A038554(m) = (m XOR
 *            floor(m/2)) mod 2^floor(log_2(m)) for m >= 2, A038554(0) =
 *            A038554(1) = 0
 * Range:     u8 n <= 1023, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static idx_t A038554_a(idx_t m)
{
    if (m <= 1)
        return 0;
    unsigned k = 0;
    idx_t t = m;
    while (t > 1) {
        t >>= 1;
        k++;
    }
    idx_t mask = (((idx_t)1) << k) - 1;
    return (m ^ (m >> 1)) & mask;
}

seq_t a(idx_t n)
{
    idx_t r = A038554_a(A038554_a(n));
    return (seq_t)r;
}
