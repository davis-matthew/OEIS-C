/*
 * A341487  Second row of A341458.
 * https://oeis.org/A341487
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A341458(2,n) = A000069^{-1}(A341288(A000069(2),
 *            A000069(n))); A000069(2)=2, so the product swaps adjacent bit
 *            pairs of the n-th odious number, then a(n) = floor(m/2)+1
 * Range:     u8 n <= 128, u16 n <= 2048, u32 n <= 2048, u64 n <= 2048,
 *            u128 n <= 2048, big any n
 * Validated: full, pass, 2048 terms through n = 2048 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = n - 1;
    idx_t x = m;
    int parity = 0;
    while (x) {
        parity ^= (int)(x & 1);
        x >>= 1;
    }
    seq_t od = (seq_t)m * 2 + (seq_t)(parity ? 0 : 1);
    seq_t res = 0;
    int p = 0;
    while (od != 0) {
        if ((int)(od & 1))
            res |= (seq_t)1 << (p ^ 1);
        od >>= 1;
        p++;
    }
    return (res >> 1) + 1;
}
