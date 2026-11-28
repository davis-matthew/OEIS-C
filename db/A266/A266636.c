/*
 * A266636  Permutation of natural numbers: a(n) =
 *          A126760(A264966(A007310(n))).
 * https://oeis.org/A266636
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A126760(A264966(A007310(n))); A007310(n) = 3n-1-(n mod
 *            2); A264966 = base-2 adjusted reverse of base-3 adjusted
 *            reverse; A126760(0)=0, a(2n)=a(n), a(3n)=a(n), a(6n+1)=2n+1,
 *            a(6n+5)=2n+2
 * Range:     u8 n <= 81, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A266636_adjrev(seq_t n, unsigned base)
{
    if (n == 0)
        return (seq_t)0;
    seq_t pw = 1;
    seq_t tmp = n;
    while (tmp % base == 0) {
        tmp /= base;
        pw *= base;
    }
    seq_t rev = 0;
    while (tmp > 0) {
        rev = rev * base + (tmp % base);
        tmp /= base;
    }
    return rev * pw;
}

static seq_t A266636_A126760(seq_t m)
{
    while (m > 0) {
        seq_t r = m % 6;
        if (r == 1)
            return (seq_t)2 * ((m - 1) / 6) + 1;
        if (r == 5)
            return (seq_t)2 * ((m - 5) / 6) + 2;
        if (m % 2 == 0)
            m /= 2;
        else
            m /= 3;
    }
    return (seq_t)0;
}

seq_t a(idx_t n)
{
    seq_t s = (seq_t)n;
    seq_t m = 3 * s - 1 - (s & 1);
    m = A266636_adjrev(m, 3);
    m = A266636_adjrev(m, 2);
    return A266636_A126760(m);
}
