/*
 * A085217  Factorial expansions of the entries in A085216.
 * https://oeis.org/A085217
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, base, fini
 * Formula:   a(n) = decimal-digit string of the factorial-base (A007623)
 *            expansion of A085216(n); A085216(n) is the number whose
 *            factorial expansion is that of x followed by that of y, n =
 *            s(s+1)/2 + x, y = s - x
 * Range:     u8 n <= 11, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A085216_a(idx_t n)
{
    idx_t s = 0;
    while (((s + 1) * (s + 2)) / 2 <= n) ++s;
    idx_t x = n - (s * (s + 1)) / 2;
    idx_t y = s - x;

    unsigned len_y = 0;
    idx_t t = y;
    unsigned r = 2;
    while (t > 0) {
        t /= r;
        ++r;
        ++len_y;
    }

    seq_t result = (seq_t)y;

    seq_t fact = 1;
    for (unsigned i = 2; i <= len_y + 1; ++i) fact *= (seq_t)i;

    t = x;
    unsigned k = 0;
    while (t > 0) {
        idx_t radix = (idx_t)(k + 2);
        idx_t d = t % radix;
        t /= radix;
        if (d) result += fact * (seq_t)d;
        fact *= (seq_t)(len_y + k + 2);
        ++k;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = A085216_a(n);
    seq_t res = 0;
    seq_t pos = 1;
    unsigned r = 2;
    while (v > 0) {
        seq_t d = v % r;
        v /= r;
        res += d * pos;
        pos *= 10;
        ++r;
    }
    return res;
}
