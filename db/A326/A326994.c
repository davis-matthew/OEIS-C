/*
 * A326994  Fourth quadrisection of A133058.
 * https://oeis.org/A326994
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A133058(4n+3), where A133058(0)=A133058(1)=1 and, for
 *            m>1, A133058(m) = A133058(m-1)+m+1 if gcd(A133058(m-1),m)=1,
 *            else A133058(m-1)/gcd(A133058(m-1),m)
 * Range:     u8 n <= 12, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A326994_gcd(seq_t x, seq_t y)
{
    while (y != (seq_t)0) {
        seq_t t = y;
        y = x % y;
        x = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t target = n * 4 + 3;
    seq_t prev = (seq_t)1;
    for (idx_t i = 2; i <= target; ++i) {
        seq_t g = A326994_gcd(prev, (seq_t)i);
        if (g == (seq_t)1)
            prev = prev + (seq_t)i + (seq_t)1;
        else
            prev = prev / g;
    }
    return prev;
}
