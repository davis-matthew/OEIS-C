/*
 * A268728  Square array A(row,col) = B(row,(2*col)-1), where B(p,2q-1) = 0 if
 *          gcd(p,2q-1) > 1, and A269158(p,q) otherwise. Array is read by
 *          descending antidiagonals as A(1,1), A(1,2), A(2,1), A(1,3),
 *          A(2,2), A(3,1), ...
 * https://oeis.org/A268728
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = B(r,2c-1) for the n-th term of the antidiagonal reading
 *            of A(r,c); B(p,q) = 0 if gcd(p,q)>1, else F(p,q), with
 *            F(p<=1,q)=0, F(p odd,q)=F(q mod p,p) XOR (p AND q), F(p
 *            even,q)=F(p/2,q) XOR (q XOR (q>>1))
 * Range:     u8 n <= 8386, u16 n <= 32896, u32 n <= 32896, u64 n <= 32896,
 *            u128 n <= 32896, big any n
 * Validated: full, pass, 32896 terms through n = 32896 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A268728_gcd(uint64_t a, uint64_t b)
{
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static seq_t A268728_f(seq_t p, seq_t q)
{
    seq_t r = 0;
    while (p > 1) {
        if (p & 1) {
            seq_t m = q % p;
            r ^= (p & q);
            q = p;
            p = m;
        } else {
            r ^= (q ^ (q >> 1));
            p >>= 1;
        }
    }
    return r;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t lo = 0, hi = 1;
    while (((__uint128_t)hi * (hi + 1)) / 2 < N) hi <<= 1;
    while (lo + 1 < hi) {
        uint64_t mid = lo + ((hi - lo) >> 1);
        if (((__uint128_t)mid * (mid + 1)) / 2 >= N) hi = mid; else lo = mid;
    }
    uint64_t S = hi;
    uint64_t prev = (uint64_t)(((__uint128_t)S * (S - 1)) / 2);
    uint64_t row = N - prev;
    uint64_t col = S - row + 1;
    uint64_t q = 2 * col - 1;
    if (A268728_gcd(row, q) > 1) return (seq_t)0;
    return A268728_f((seq_t)row, (seq_t)q);
}
