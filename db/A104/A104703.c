/*
 * A104703  Numbers n such that in rearrangement A104696, they are shifted to
 *          the left (position of n in A104696 is less than n ).
 * https://oeis.org/A104703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th number m with A104696(m) < m (A104696 is an
 *            involution, so position of m equals A104696(m)); found by linear
 *            scan. m qualifies iff its most significant odd digit other than
 *            5 is 7 or 9
 * Range:     u8 n <= 32, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool A104703_shifted(uint64_t m)
{
    bool res = false;
    while (m) {
        unsigned d = (unsigned)(m % 10);
        if ((d & 1) && d != 5) res = (d > 5);
        m /= 10;
    }
    return res;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A104703_shifted(m)) count++;
    }
    return (seq_t)m;
}
