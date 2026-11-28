/*
 * A369657  a(n) = A356253(n) - A003415(n).
 * https://oeis.org/A369657
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A356253(n) - A003415(n); A356253 = largest coefficient of
 *            Product (x + p_k) over prime factors of n with multiplicity,
 *            A003415 = arithmetic derivative n' = Sum_{p^e || n} e*n/p
 * Range:     u8 n <= 95, u16 n <= 4095, u32 n <= 30030, u64 n <= 30030,
 *            u128 n <= 30030, big any n
 * Validated: full, pass, 30030 terms through n = 30030 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;

    uint64_t fl[70];
    size_t m = 0;
    uint64_t rem = (uint64_t)n;
    seq_t deriv = 0;
    seq_t N = (seq_t)n;

    for (uint64_t p = 2; p * p <= rem; p += (p == 2 ? 1 : 2)) {
        int e = 0;
        while (rem % p == 0) {
            rem /= p;
            e++;
            fl[m++] = p;
        }
        if (e > 0) deriv += (N / (seq_t)p) * (seq_t)e;
    }
    if (rem > 1) {
        fl[m++] = rem;
        deriv += N / (seq_t)rem;
    }

    seq_t coeff[70];
    for (size_t i = 0; i < 70; ++i) coeff[i] = 0;
    coeff[0] = 1;
    for (size_t i = 0; i < m; ++i) {
        seq_t pv = (seq_t)fl[i];
        for (size_t j = i + 1; j > 0; --j) {
            coeff[j] += coeff[j - 1] * pv;
        }
    }

    seq_t mx = coeff[0];
    for (size_t i = 1; i <= m; ++i) {
        if (coeff[i] > mx) mx = coeff[i];
    }
    return mx - deriv;
}
