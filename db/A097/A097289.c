/*
 * A097289  Contains exactly once every pair (i,j) satisfying 0 < i <= j.
 * https://oeis.org/A097289
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   A097283 with m inserted right after its first occurrence; blocks
 *            by sum s: 1,1,2,2 for s=3, then 1,s-1,s-1,(i,s-i) pairs for
 *            i=2..floor((s-1)/2) for s>=4
 * Range:     u8 n <= 98, u16 n <= 98, u32 n <= 98, u64 n <= 98, u128 n <= 98,
 *            big any n
 * Validated: partial, pass, 98 terms through n = 98 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n <= 2) return (seq_t)1;
    if (n <= 4) return (seq_t)2;
    idx_t rem = n - 5;
    idx_t s = 4;
    for (;;) {
        idx_t len = 2 * ((s - 1) / 2) + 1;
        if (rem < len) break;
        rem -= len;
        s++;
    }
    if (rem == 0) return (seq_t)1;
    if (rem <= 2) return (seq_t)(s - 1);
    idx_t k = rem - 3;
    idx_t i = 2 + k / 2;
    if ((k & 1) == 0) return (seq_t)i;
    return (seq_t)(s - i);
}
