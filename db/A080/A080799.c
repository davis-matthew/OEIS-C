/*
 * A080799  Number of divide by 2 and add 1 operations required to reach
 *          ...,7,8,4,2,1 when started at n.
 * https://oeis.org/A080799
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = A023416(n+1) + floor(log_2(n+1)) + 4
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A023416_a(idx_t n)
{
    if (n == 0)
        return 1;
    seq_t cnt = 0;
    while (n) {
        if ((n & 1) == 0)
            cnt++;
        n >>= 1;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    unsigned lg = 0;
    idx_t t = m;
    while (t > 1) {
        t >>= 1;
        lg++;
    }
    return A023416_a(m) + (seq_t)lg + 4;
}
