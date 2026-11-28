/*
 * A049708  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A049704.
 * https://oeis.org/A049708
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T(i,j) = 1 + Sum_{q=1..i}
 *            #{1<=p<=floor(j*(i-q)/i): gcd(p,q)=1} for i>0; T(0,0)=0,
 *            T(0,j>0)=1
 * Range:     u8 n <= 17, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static idx_t A049708_gcd(idx_t a, idx_t b)
{
    while (b != 0) {
        idx_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static seq_t A049708_T(idx_t i, idx_t j)
{
    if (i == 0) return (seq_t)(j == 0 ? 0 : 1);
    seq_t count = 1;
    for (idx_t q = 1; q <= i; ++q) {
        idx_t maxP = (j * (i - q)) / i;
        for (idx_t p = 1; p <= maxP; ++p) {
            if (A049708_gcd(p, q) == 1) ++count;
        }
    }
    return count;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t i = 0; i <= n; ++i) {
        sum += A049708_T(i, n - i);
    }
    return sum;
}
