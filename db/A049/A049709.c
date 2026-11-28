/*
 * A049709  a(n) = (1/2) * Sum_{i=0..n} T(i,n-i), array T as in A049704.
 * https://oeis.org/A049709
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/2) * Sum_{i=0..n} T(i,n-i), T(i,j) = number of
 *            nonnegative slopes of lines through two points of {(x,y):
 *            0<=x<=i, 0<=y<=j-j*x/i}; T(0,0)=0, T(0,j)=1,
 *            T(i,j)=1+Sum_{q=1..i} #{1<=p<=floor(j*(i-q)/i): gcd(p,q)=1}
 * Range:     u8 n <= 17, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 43 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A049709_gcd(uint64_t a, uint64_t b)
{
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static uint64_t A049709_T(uint64_t i, uint64_t j)
{
    if (i == 0) return j == 0 ? 0 : 1;
    uint64_t count = 1;
    for (uint64_t q = 1; q <= i; ++q) {
        uint64_t maxP = j * (i - q) / i;
        for (uint64_t p = 1; p <= maxP; ++p) {
            if (A049709_gcd(p, q) == 1) ++count;
        }
    }
    return count;
}

seq_t a(idx_t n)
{
    seq_t sum = 0;
    for (uint64_t i = 0; i <= (uint64_t)n; ++i) {
        sum += (seq_t)A049709_T(i, (uint64_t)n - i);
    }
    return sum / 2;
}
