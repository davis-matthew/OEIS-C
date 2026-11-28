/*
 * A104704  Numbers n such that in rearrangement A104696, they stay in place
 *          (position of n in A104696 is equal to n ).
 * https://oeis.org/A104704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th positive integer whose decimal digits all lie in
 *            {0,2,4,5,6,8} (fixed points of A104696, an involution); computed
 *            by digit-wise unranking
 * Range:     u8 n <= 35, u16 n <= 35, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const unsigned nz[5] = {2, 4, 5, 6, 8};
    static const unsigned dg[6] = {0, 2, 4, 5, 6, 8};
    uint64_t r = (uint64_t)n - 1;
    uint64_t p = 1;
    int len = 1;
    while (r / p >= 5) {
        r -= 5 * p;
        p *= 6;
        len++;
    }
    seq_t res = (seq_t)nz[r / p];
    r %= p;
    for (int i = 1; i < len; i++) {
        p /= 6;
        res = res * 10 + (seq_t)dg[r / p];
        r %= p;
    }
    return res;
}
