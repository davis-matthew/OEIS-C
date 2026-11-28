/*
 * A016012  a(n) = (tau(n^n)+n-1)/n.
 * https://oeis.org/A016012
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   tau(n^n) = Prod (1 + e_i n) = Sum_j E_j n^j (E_j elementary symmetric in the
 *            exponents e_i of n), so a(n) = 1 + Sum_{j>=1} E_j n^(j-1)
 * Range:     u8 n <= 29, u16 n <= 167, u32 n <= 1259, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products and sums only, so the value is exact mod 2^w in fixed widths */
seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n, ex[64];
    int c = 0;
    for (uint64_t p = 2; p * p <= m; p++)
        if (m % p == 0) { ex[c] = 0; while (m % p == 0) { m /= p; ex[c]++; } c++; }
    if (m > 1) ex[c++] = 1;
    seq_t E[65];
    E[0] = 1;
    for (int j = 1; j <= c; j++) E[j] = 0;
    for (int i = 0; i < c; i++)
        for (int j = i + 1; j >= 1; j--) E[j] += E[j - 1] * (seq_t)ex[i];
    seq_t r = 1, pw = 1;
    for (int j = 1; j <= c; j++) { r += E[j] * pw; pw *= (seq_t)n; }
    return r;
}
