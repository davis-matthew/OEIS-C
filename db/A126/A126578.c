/*
 * A126578  a(n) = denominator of the sum of reciprocals of the terms in n-th
 *          row of triangle A077581.
 * https://oeis.org/A126578
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = denominator of Sum_{k in row n of A077581} 1/k, where row
 *            n holds the n smallest positive integers coprime to n
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 11, u64 n <= 17, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A126578_gcd(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static idx_t A126578_gcd_idx(idx_t a, idx_t b)
{
    while (b != 0) {
        idx_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t p = 0, q = 1;
    idx_t count = 0, cand = 0;
    while (count < n) {
        ++cand;
        if (A126578_gcd_idx(cand, n) != 1)
            continue;
        ++count;
        seq_t k = (seq_t)cand;
        seq_t g = A126578_gcd(q, k);
        seq_t kg = k / g;
        seq_t num = p * kg + q / g;
        seq_t L = q * kg;
        seq_t h = A126578_gcd(num, L);
        p = num / h;
        q = L / h;
    }
    return q;
}
