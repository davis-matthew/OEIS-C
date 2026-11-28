/*
 * A126577  a(n) = numerator of the sum of reciprocals of the terms in n-th
 *          row of triangle A077581.
 * https://oeis.org/A126577
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  frac, nonn
 * Formula:   a(n) = numerator of Sum_{k=1..n} 1/t(n,k), where t(n,1..n) are
 *            the n smallest positive integers coprime to n (row n of
 *            A077581); computed with a common denominator L = lcm of the row,
 *            then the sum reduced by gcd
 * Range:     u8 n <= 5, u16 n <= 5, u32 n <= 11, u64 n <= 17, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 22 terms through n = 22 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static idx_t A126577_gcd_idx(idx_t a, idx_t b)
{
    while (b != 0) {
        idx_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static seq_t A126577_gcd_seq(seq_t a, seq_t b)
{
    while (b != 0) {
        seq_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;

    /* Pass 1: lcm of the row entries */
    seq_t L = 1;
    idx_t cnt = 0;
    idx_t x = 0;
    while (cnt < n) {
        ++x;
        if (A126577_gcd_idx(x, n) == 1) {
            ++cnt;
            seq_t sx = (seq_t)x;
            L = L / A126577_gcd_seq(L, sx) * sx;
        }
    }

    /* Pass 2: sum of L/x */
    seq_t S = 0;
    cnt = 0;
    x = 0;
    while (cnt < n) {
        ++x;
        if (A126577_gcd_idx(x, n) == 1) {
            ++cnt;
            S += L / (seq_t)x;
        }
    }

    seq_t g = A126577_gcd_seq(S, L);
    return S / g;
}
