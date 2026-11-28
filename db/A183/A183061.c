/*
 * A183061  First differences of A183060.
 * https://oeis.org/A183061
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0, a(1)=1; for n>=2, a(n) = 1 + 2*3^(wt(n-1)-1), where wt =
 *            binary weight (A000120)
 * Range:     u8 n <= 63, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n == 1) return (seq_t)1;

    unsigned int bits = (unsigned int)__builtin_popcountll((unsigned long long)(n - 1));
    seq_t val = 1;
    for (unsigned int i = 1; i < bits; ++i) {
        val = val * 3;
    }
    return (seq_t)1 + (seq_t)2 * val;
}
