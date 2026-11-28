/*
 * A268931  Square array: A(i,j) = F(A065091(i),A065091(j)), where F(a,b) is
 *          the dyadic function defined in A269158. Array is read by
 *          descending antidiagonals as A(1,1), A(1,2), A(2,1), A(1,3),
 *          A(2,2), A(3,1), ...
 * https://oeis.org/A268931
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A(i,j) = F(P(i),P(j)) with P(k) = A065091(k) = k-th odd prime;
 *            F(p,q) = 0 if p<=1; F(p,q) = F(q mod p, p) XOR (p AND q) if p is
 *            odd; F(p,q) = F(p/2,q) XOR (q XOR (q>>1)) if p is even; array
 *            read by descending antidiagonals
 * Range:     u8 n <= 5724, u16 n <= 9591, u32 n <= 9591, u64 n <= 9591,
 *            u128 n <= 9591, big any n
 * Validated: full, pass, 9591 terms through n = 9591 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A268931_oddprime(uint64_t k)
{
    uint64_t cnt = 0, c = 1;
    while (cnt < k) {
        c += 2;
        int ok = 1;
        for (uint64_t d = 3; d * d <= c; d += 2) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) cnt++;
    }
    return c;
}

static uint64_t A268931_F(uint64_t p, uint64_t q)
{
    if (p <= 1) return 0;
    if (p & 1) return A268931_F(q % p, p) ^ (p & q);
    return A268931_F(p >> 1, q) ^ (q ^ (q >> 1));
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t S = 1;
    while (S * (S + 1) / 2 < N) S++;
    uint64_t prev = S * (S - 1) / 2;
    uint64_t row = N - prev;
    uint64_t col = S - row + 1;
    uint64_t p = A268931_oddprime(row);
    uint64_t q = A268931_oddprime(col);
    return (seq_t)A268931_F(p, q);
}
