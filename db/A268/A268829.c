/*
 * A268829  Square array A(row,col) = B(row,(2*col)-1), where B(p,q) = 0 if
 *          gcd(p,q) > 1, and 1 + 2*F(p,q) otherwise, where F is defined as in
 *          A269158. Array is read by descending antidiagonals as A(1,1),
 *          A(1,2), A(2,1), A(1,3), A(2,2), A(3,1), ...
 * https://oeis.org/A268829
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = B(i,2j-1), (i,j) the n-th cell by descending
 *            antidiagonals; B(p,q)=0 if gcd(p,q)>1, else 1+2*F(p,q), F as in
 *            A269158
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A268829_diag(uint64_t n)
{
    uint64_t lo = 0, hi = 1;
    while (((__uint128_t)hi * (hi + 1)) / 2 < n) hi <<= 1;
    while (lo + 1 < hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        if (((__uint128_t)mid * (mid + 1)) / 2 >= n) hi = mid;
        else lo = mid;
    }
    return hi;
}

static seq_t A268829_f(seq_t p, seq_t q)
{
    if (p <= 1) return (seq_t)0;
    if (p & (seq_t)1) {
        seq_t m = q % p;
        return A268829_f(m, p) ^ (p & q);
    }
    return A268829_f(p >> 1, q) ^ (q ^ (q >> 1));
}

static seq_t A268829_gcd(seq_t x, seq_t y)
{
    while (y != 0) {
        seq_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t S = A268829_diag(N);
    uint64_t prev = (uint64_t)(((__uint128_t)S * (S - 1)) / 2);
    uint64_t row = N - prev;
    uint64_t col = S - row + 1;
    seq_t p = (seq_t)row;
    seq_t q = (seq_t)2 * (seq_t)col - (seq_t)1;
    if (A268829_gcd(p, q) > (seq_t)1) return (seq_t)0;
    return (seq_t)1 + (seq_t)2 * A268829_f(p, q);
}
