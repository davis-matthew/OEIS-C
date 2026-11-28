/*
 * A023616  Self-convolution of A023532.
 * https://oeis.org/A023616
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n+1} b(i)*b(n+1-i), where b = A023532 (b(k)=0
 *            if 8k+9 is a perfect square, else 1)
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static int A023532_a(uint64_t k)
{
    uint64_t v = 8 * k + 9;
    uint64_t s = (uint64_t)sqrt((double)v);
    while (s * s > v) s--;
    while ((s + 1) * (s + 1) <= v) s++;
    return (s * s == v) ? 0 : 1;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t i;
    /* b(0)=0, so only i = 1..n contribute */
    for (i = 1; i <= n; i++) {
        if (A023532_a(i) && A023532_a(n + 1 - i))
            cnt++;
    }
    return (seq_t)cnt;
}
