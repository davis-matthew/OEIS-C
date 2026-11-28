/*
 * A102153  Iccanobirt primes (3 of 15): Prime numbers in A102113.
 * https://oeis.org/A102153
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A102113(A102133(n)): search the terms b(k) of A102113,
 *            b(k) = b(k-1) + R(b(k-2)) + R(b(k-3)), b(0)=0, b(1)=0, b(2)=1,
 *            and return the n-th one that is prime (Miller-Rabin test)
 * Range:     u8 n <= 3, u16 n <= 3, u32 n <= 5, u64 n <= 6, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   reverse_digits
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/reverse_digits.h"

static const unsigned A102153_small_primes[20] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71
};

static bool A102153_is_big(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 200; i++)
        t *= 2;
    return t != 0;
}

static seq_t A102153_addm(seq_t x, seq_t y, seq_t m)
{
    /* x, y < m; overflow-safe */
    if (x >= m - y)
        return x - (m - y);
    return x + y;
}

static seq_t A102153_mulm(seq_t x, seq_t y, seq_t m, bool big)
{
    seq_t r = 0;
    x %= m;
    y %= m;
    if (big)
        return (x * y) % m;
    while (y > 0) {
        if (y % 2 != 0)
            r = A102153_addm(r, x, m);
        x = A102153_addm(x, x, m);
        y /= 2;
    }
    return r;
}

static seq_t A102153_powm(seq_t b, seq_t e, seq_t m, bool big)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if (e % 2 != 0)
            r = A102153_mulm(r, b, m, big);
        b = A102153_mulm(b, b, m, big);
        e /= 2;
    }
    return r;
}

static bool A102153_is_prime(seq_t n, bool big)
{
    int i, s, r;
    seq_t d, nm1;
    if (n < 2)
        return false;
    for (i = 0; i < 20; i++) {
        seq_t p = (seq_t)A102153_small_primes[i];
        if (n == p)
            return true;
        if (n % p == 0)
            return false;
    }
    nm1 = n - 1;
    d = nm1;
    s = 0;
    while (d % 2 == 0) {
        d /= 2;
        s++;
    }
    for (i = 0; i < 20; i++) {
        seq_t b = (seq_t)A102153_small_primes[i];
        seq_t x = A102153_powm(b, d, n, big);
        bool ok = false;
        if (x == 1 || x == nm1)
            continue;
        for (r = 1; r < s; r++) {
            x = A102153_mulm(x, x, n, big);
            if (x == nm1) {
                ok = true;
                break;
            }
        }
        if (!ok)
            return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    bool big = A102153_is_big();
    seq_t p3 = 0, p2 = 0, p1 = 1; /* b(k-3), b(k-2), b(k-1) */
    idx_t count = 0;

    for (;;) {
        seq_t next = p1 + reverse_digits(p2) + reverse_digits(p3);
        p3 = p2;
        p2 = p1;
        p1 = next;
        if (A102153_is_prime(next, big)) {
            count++;
            if (count == n)
                return next;
        }
    }
}
