/*
 * A104702  Numbers n such that in rearrangement A104696, they are shifted to
 *          the right (position of n in A104696 is larger than n).
 * https://oeis.org/A104702
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th m such that Position[A104696, m] > m. A104696 is an
 *            involution, so this means A104696(m) > m, i.e. the most
 *            significant digit in {1,3,7,9} is 1 or 3. Computed by a linear
 *            scan
 * Range:     u8 n <= 32, u16 n <= 32, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A104702_shifted(uint64_t m)
{
    int state = 0;
    while (m) {
        unsigned d = (unsigned)(m % 10);
        if (d == 1 || d == 3) state = 1;
        else if (d == 7 || d == 9) state = 0;
        m /= 10;
    }
    return state;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    uint64_t cnt = 0;
    while (cnt < (uint64_t)n) {
        ++m;
        if (A104702_shifted(m)) ++cnt;
    }
    return (seq_t)m;
}
