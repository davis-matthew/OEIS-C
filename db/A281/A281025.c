/*
 * A281025  Partial sums of A066570.
 * https://oeis.org/A281025
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..n} A066570(i), where A066570(i) = product of
 *            k<=i with gcd(k,i)>1 (empty product 1)
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 17, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 27 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline idx_t A281025_gcd(idx_t a, idx_t b)
{
    while (b) {
        idx_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static seq_t A066570_a(idx_t n)
{
    if (n <= 1)
        return (seq_t)1;

    seq_t res = (seq_t)1;
    for (idx_t k = 2; k <= n; ++k) {
        if (A281025_gcd(k, n) > 1)
            res *= (seq_t)k;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t s = (seq_t)0;
    for (idx_t i = 1; i <= n; ++i)
        s += A066570_a(i);
    return s;
}
