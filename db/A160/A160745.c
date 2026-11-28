/*
 * A160745  First differences of A160744.
 * https://oeis.org/A160745
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*2^wt(floor((n-1)/2)), i.e. 3*A060632(n-1), where wt =
 *            binary weight
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t half = (uint64_t)(n - 1) >> 1;
    unsigned int pc = 0;
    while (half) {
        half &= half - 1;
        pc++;
    }
    seq_t result = (seq_t)3;
    result <<= pc;
    return result;
}
