/*
 * A102158  Iccanobirt primes (8 of 15): Prime numbers in A102118.
 * https://oeis.org/A102158
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = A102118(A102138(n)); search: generate A102118 by b(0)=0,
 *            b(1)=0, b(2)=1, b(k)=rev(b(k-1)+b(k-2)+b(k-3)), and return the
 *            n-th term that is prime (trial division by small primes, then
 *            Miller-Rabin)
 * Range:     u8 n <= 4, u16 n <= 4, u32 n <= 5, u64 n <= 5, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

/* Reverse the decimal digits of v. Returns false if a value overflows seq_t. */
static bool A102158_rev(seq_t v, seq_t *out)
{
    seq_t r = 0;
    while (v > 0) {
        seq_t d = v % 10;
        seq_t t = r * 10;
        if (t / 10 != r) return false;
        seq_t u = t + d;
        if (u < t) return false;
        r = u;
        v /= 10;
    }
    *out = r;
    return true;
}

/* (x + y) mod m for x, y < m, without overflow */
static seq_t A102158_addm(seq_t x, seq_t y, seq_t m)
{
    seq_t c = m - y;
    if (x >= c) return x - c;
    return x + y;
}

/* (x * y) mod m by doubling and adding, so nothing overflows */
static seq_t A102158_mulm(seq_t x, seq_t y, seq_t m)
{
    seq_t r = 0;
    x %= m;
    while (y > 0) {
        if (y % 2 == 1) r = A102158_addm(r, x, m);
        x = A102158_addm(x, x, m);
        y /= 2;
    }
    return r;
}

static seq_t A102158_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    r %= m;
    b %= m;
    while (e > 0) {
        if (e % 2 == 1) r = A102158_mulm(r, b, m);
        b = A102158_mulm(b, b, m);
        e /= 2;
    }
    return r;
}

static const unsigned A102158_sp[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151,
    157, 163, 167, 173, 179, 181, 191, 193, 197, 199, 211, 223, 227, 229, 233,
    239, 241, 251
};

static bool A102158_isprime(seq_t v)
{
    size_t np = sizeof(A102158_sp) / sizeof(A102158_sp[0]);
    if (v < 2) return false;
    for (size_t i = 0; i < np; ++i) {
        seq_t p = (seq_t)A102158_sp[i];
        if (v == p) return true;
        if (v % p == 0) return false;
    }
    /* v > 251 here and has no prime factor below 257 */
    seq_t vm1 = v - 1;
    seq_t d = vm1;
    unsigned s = 0;
    while (d % 2 == 0) { d /= 2; ++s; }
    for (size_t i = 0; i < 24; ++i) {
        seq_t base = (seq_t)A102158_sp[i];
        seq_t x = A102158_powm(base, d, v);
        if (x == 1 || x == vm1) continue;
        bool comp = true;
        for (unsigned r = 1; r < s; ++r) {
            x = A102158_mulm(x, x, v);
            if (x == vm1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    seq_t x = 0, y = 0, z = 1; /* b(k-3), b(k-2), b(k-1) */
    idx_t count = 0;
    /* b(0..2) = 0,0,1: none prime */
    for (idx_t k = 3; k < 1000000; ++k) {
        seq_t s1 = x + y;
        if (s1 < x) return 0;          /* overflow: term does not fit */
        seq_t s = s1 + z;
        if (s < s1) return 0;
        seq_t b;
        if (!A102158_rev(s, &b)) return 0;
        x = y;
        y = z;
        z = b;
        if (A102158_isprime(b)) {
            ++count;
            if (count == n)
                return b;
        }
    }
    return 0;
}
