/*
 * A102165  Iccanobirt primes (15 of 15): Prime numbers in A102125.
 * https://oeis.org/A102165
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = A102125(A102145(n)): walk the recurrence b(k) =
 *            R(R(b(k-1)) + R(b(k-2)) + R(b(k-3))), b(0)=0, b(1)=0, b(2)=1 (R
 *            = digit reversal) and return the n-th term that is prime (trial
 *            division by small primes, then Miller-Rabin)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 8, u128 n <= 10,
 *            big any n
 * Validated: partial, pass, 11 terms through n = 11 (2026-11-21)
 * Helpers:   reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/reverse_digits.h"

/* (a + b) mod m for a, b < m, without overflow */
static seq_t A102165_addm(seq_t x, seq_t y, seq_t m)
{
    seq_t t = m - y;
    if (x >= t) return x - t;
    return x + y;
}

/* (a * b) mod m by doubling, without overflow */
static seq_t A102165_mulm(seq_t x, seq_t y, seq_t m)
{
    seq_t r = 0;
    x %= m;
    while (y > 0) {
        if (y % 2 != 0) r = A102165_addm(r, x, m);
        x = A102165_addm(x, x, m);
        y /= 2;
    }
    return r;
}

static seq_t A102165_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1 % m;
    b %= m;
    while (e > 0) {
        if (e % 2 != 0) r = A102165_mulm(r, b, m);
        b = A102165_mulm(b, b, m);
        e /= 2;
    }
    return r;
}

static bool A102165_isprime(seq_t n)
{
    static const int sp[25] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41,
                               43, 47, 53, 59, 61, 67, 71, 73, 79, 83, 89, 97};
    if (n < 2) return false;
    for (int i = 0; i < 25; ++i) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    /* n > 97 and has no factor <= 97 */
    if (n < 97 * 97 + 0) return true;
    seq_t nm1 = n - 1;
    seq_t d = nm1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; ++s; }
    for (int i = 0; i < 20; ++i) {
        seq_t base = sp[i];
        seq_t x = A102165_powm(base, d, n);
        if (x == 1 || x == nm1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = A102165_mulm(x, x, n);
            if (x == nm1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    seq_t x0 = 0, x1 = 0, x2 = 1; /* b(k-3), b(k-2), b(k-1) */
    idx_t count = 0;
    for (long k = 3; k < 100000L; ++k) {
        seq_t r = reverse_digits(x0) + reverse_digits(x1) + reverse_digits(x2);
        seq_t cur = reverse_digits(r);
        x0 = x1; x1 = x2; x2 = cur;
        if (A102165_isprime(cur)) {
            ++count;
            if (count == n) return cur;
        }
    }
    return 0;
}
