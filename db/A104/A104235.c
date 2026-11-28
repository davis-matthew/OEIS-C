/*
 * A104235  Numbers n such that A102370(n) = n.
 * https://oeis.org/A104235
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th x >= 0 with A102370(x) = x, i.e. no k>=1 has x+k ≡ 0
 *            (mod 2^k); found by search over multiples of 4
 * Range:     u8 n <= 47, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A104235_fixed(seq_t x)
{
    seq_t pw = 2;
    for (unsigned k = 1; ; ++k)
    {
        seq_t val = x + (seq_t)k;
        if (pw > val) break;
        if ((val & (pw - 1)) == 0) return 0;
        pw <<= 1;
        if (pw == 0) break;
    }
    return 1;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    idx_t count = 1;
    seq_t x = 0;
    for (;;)
    {
        x += 4;
        if (A104235_fixed(x))
        {
            ++count;
            if (count == n) return x;
        }
    }
}
