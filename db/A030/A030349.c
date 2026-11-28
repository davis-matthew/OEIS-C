/*
 * A030349  (# 1's)-(# 0's) in first n terms of A030341.
 * https://oeis.org/A030349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} f(d(i)), where d(i) is the i-th term of
 *            A030341 (base-3 digits of 1,2,3,... each written
 *            least-significant first) and f(1)=+1, f(0)=-1, f(2)=0
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    long long sum = 0;
    idx_t rem = n;
    idx_t m = 1;
    while (rem > 0)
    {
        idx_t t = m;
        while (t > 0 && rem > 0)
        {
            idx_t d = t % 3;
            if (d == 1)
                sum++;
            else if (d == 0)
                sum--;
            t /= 3;
            rem--;
        }
        m++;
    }
    return (seq_t)sum;
}
