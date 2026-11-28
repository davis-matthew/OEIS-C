/*
 * A085145  Positions of 0 in A085144.
 * https://oeis.org/A085145
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position (starting at 0) of the n-th zero in A085144,
 *            where A085144(0)=0, A085144(2k)=A085144(k)+1,
 *            A085144(2k+1)=-A085144(k); found by scanning m = 0,1,2,
 * Range:     u8 n <= 45, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A085144_val(uint64_t m)
{
    int v = 0;
    int i;
    int top = 63;
    while (top >= 0 && !((m >> top) & 1)) top--;
    for (i = top; i >= 0; i--) {
        if ((m >> i) & 1) v = -v;
        else v = v + 1;
    }
    return v;
}

seq_t a(idx_t n)
{
    static uint64_t cache_m = 0;      /* last zero position found */
    static uint64_t cache_n = 0;      /* its index (1-based), 0 = none */
    uint64_t m, cnt;
    if (n == 0) return 0;
    if (cache_n != 0 && cache_n <= (uint64_t)n) {
        m = cache_m;
        cnt = cache_n;
    } else {
        m = 0;
        cnt = 1;               /* m = 0 is the first zero */
    }
    while (cnt < (uint64_t)n) {
        m++;
        if (A085144_val(m) == 0) cnt++;
    }
    cache_m = m;
    cache_n = cnt;
    return (seq_t)m;
}
