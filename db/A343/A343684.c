/*
 * A343684  Triangle read by rows: T(n,k). Row n lists the numerators of a
 *          finite sum of fractions which results from Sum_{j>=1}
 *          1/2^(A014682^n(j)).
 * https://oeis.org/A343684
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, frac
 * Formula:   T(n,k) = Sum_{m=1..2^n, k odd steps in Collatz orbit of m over n
 *            iterations} 2^(3^k - A014682^n(m)); row r = 0,1,..., k = 0..r;
 *            f(r) = Sum_k T(r,k)/(2^(3^k)-1)
 * Range:     u8 n <= 11, u16 n <= 17, u32 n <= 18, u64 n <= 24, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A343684_pow2(uint64_t e)
{
    seq_t result = 1;
    seq_t base = 2;
    while (e) {
        if (e & 1ULL) result = result * base;
        e >>= 1;
        if (e) base = base * base;
    }
    return result;
}

seq_t a(idx_t n)
{
    idx_t row = 0;
    while ((row + 1) * (row + 2) / 2 <= n) row++;
    idx_t k = n - row * (row + 1) / 2;

    uint64_t p3 = 1;
    for (idx_t i = 0; i < k; i++) p3 *= 3;

    seq_t total = 0;
    uint64_t cnt = 1ULL << row;
    for (uint64_t m = 1; m <= cnt; m++) {
        uint64_t v = m;
        idx_t odd = 0;
        for (idx_t i = 0; i < row; i++) {
            if (v & 1ULL) {
                v = (3 * v + 1) / 2;
                odd++;
            } else {
                v = v / 2;
            }
        }
        if (odd == k && v <= p3) {
            total += A343684_pow2(p3 - v);
        }
    }
    return total;
}
