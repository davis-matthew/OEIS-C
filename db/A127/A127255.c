/*
 * A127255  Partial sums of A127252.
 * https://oeis.org/A127255
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k=0..n} A127252(k), where A127252(k) = -1 if
 *            popcount(k) is odd and k has an even number of trailing zeros,
 *            else 1
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A127255_s(idx_t k)
{
    if (k == 0)
        return 1;
    int parity = 0;
    idx_t t = k;
    while (t) {
        parity ^= 1;
        t &= t - 1;
    }
    if (parity == 0)
        return 1;
    int tz = 0;
    t = k;
    while ((t & 1) == 0) {
        tz ^= 1;
        t >>= 1;
    }
    return tz == 0 ? -1 : 1;
}

seq_t a(idx_t n)
{
    seq_t plus = 0, minus = 0;
    idx_t k;
    for (k = 0; k <= n; k++) {
        if (A127255_s(k) > 0)
            plus++;
        else
            minus++;
        if (k == n)
            break;
    }
    return plus - minus;
}
