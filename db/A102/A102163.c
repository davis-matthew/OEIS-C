/*
 * A102163  Iccanobirt primes (13 of 15): Prime numbers in A102123.
 * https://oeis.org/A102163
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = A102123(A102143(n)); search: walk A102123 (a(k) =
 *            R(R(a(k-1)) + a(k-2) + R(a(k-3))), a(0) = 0, a(1) = 0, a(2) = 1,
 *            R = digit reversal) and return the n-th prime term, primality by
 *            trial division by small primes + Miller-Rabin in overflow-safe
 *            seq_t arithmetic
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 4, u64 n <= 7, u128 n <= 9,
 *            big any n
 * Validated: partial, pass, 10 terms through n = 10 (2026-11-21)
 * Helpers:   reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include "../utils/reverse_digits.h"

static seq_t A102163_addmod(seq_t x, seq_t y, seq_t m)
{
    /* x, y < m; no overflow */
    seq_t t = m - y;
    if (x >= t) return x - t;
    return x + y;
}

static seq_t A102163_mulmod(seq_t x, seq_t y, seq_t m)
{
    seq_t r = 0;
    x %= m;
    while (y > 0) {
        if ((y & 1) != 0) r = A102163_addmod(r, x, m);
        x = A102163_addmod(x, x, m);
        y >>= 1;
    }
    return r;
}

static seq_t A102163_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if ((e & 1) != 0) r = A102163_mulmod(r, b, m);
        e >>= 1;
        if (e > 0) b = A102163_mulmod(b, b, m);
    }
    return r;
}

static bool A102163_is_prime(seq_t x)
{
    static const unsigned small[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37,
                                     41, 43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
    const int nsmall = (int)(sizeof(small) / sizeof(small[0]));
    if (x < 2) return false;
    for (int i = 0; i < nsmall; ++i) {
        seq_t p = (seq_t)small[i];
        if (x == p) return true;
        if (x % p == 0) return false;
    }
    if (x < 97 * 97) return true;

    seq_t nm1 = x - 1;
    seq_t d = nm1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }

    for (int i = 0; i < 12; ++i) {
        seq_t base = (seq_t)small[i];
        seq_t y = A102163_powmod(base, d, x);
        if (y == 1 || y == nm1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            y = A102163_mulmod(y, y, x);
            if (y == nm1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    seq_t p3 = 0;   /* A102123(k-3) */
    seq_t p2 = 0;   /* A102123(k-2) */
    seq_t p1 = 1;   /* A102123(k-1) */
    idx_t found = 0;

    for (idx_t k = 3; k < 1000000; ++k) {
        seq_t sum = reverse_digits(p1) + p2 + reverse_digits(p3);
        seq_t cur = reverse_digits(sum);
        p3 = p2;
        p2 = p1;
        p1 = cur;
        if (A102163_is_prime(cur)) {
            ++found;
            if (found == n) return cur;
        }
    }
    return 0;
}
