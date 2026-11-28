/*
 * A373105  a(n) = sigma_10(n^2)/sigma_5(n^2).
 * https://oeis.org/A373105
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, mult
 * Formula:   multiplicative with a(p^e) = (p^(10e+5)+1)/(p^5+1) = 1 + Sum_{i=1..e} q^(2i-1)(q-1), q = p^5
 *            (products and sums only: exact mod 2^w)
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 9, u64 n <= 84, u128 n <= 7132,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    seq_t res = 1;
    for (uint64_t p = 2; m > 1; p++) {
        if (p * p > m) p = m;
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        seq_t q = (seq_t)p * (seq_t)p * (seq_t)p * (seq_t)p * (seq_t)p, pw = q, f = 1;
        for (unsigned i = 1; i <= e; i++) { f += pw * (q - 1); pw *= q * q; }
        res *= f;
    }
    return res;
}
