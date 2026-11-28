/*
 * A286706  Primes in A077309.
 * https://oeis.org/A286706
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   search: a(n) = n-th prime among A077309(k) = concat_{i=0}^{k-1}
 *            (k+i), k >= 1 (primality by trial division by small primes, then
 *            Miller-Rabin)
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 2, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 4 terms through n = 4 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static seq_t A077309_a(idx_t n)
{
    seq_t result = (seq_t)0;
    uint64_t start = (uint64_t)n;
    for (uint64_t i = 0; i < start; ++i) {
        uint64_t val = start + i;
        uint64_t x = val;
        do {
            result = result * (seq_t)10;
            x /= 10;
        } while (x);
        result = result + (seq_t)val;
    }
    return result;
}

static seq_t A286706_addm(seq_t x, seq_t y, seq_t m)
{
    seq_t t = m - y;
    if (x >= t) return x - t;
    return x + y;
}

static seq_t A286706_mulm(seq_t a, seq_t b, seq_t m)
{
    if (a == 0 || b == 0) return (seq_t)0;
    seq_t p = a * b;
    if (p / b == a) return p % m;          /* no overflow (always for big ints) */
    seq_t r = (seq_t)0;
    a %= m;
    b %= m;
    while (b > 0) {
        if (b % 2 == 1) r = A286706_addm(r, a, m);
        a = A286706_addm(a, a, m);
        b /= 2;
    }
    return r;
}

static seq_t A286706_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1 % m;
    b %= m;
    while (e > 0) {
        if (e % 2 == 1) r = A286706_mulm(r, b, m);
        b = A286706_mulm(b, b, m);
        e /= 2;
    }
    return r;
}

static bool A286706_is_prime(seq_t n)
{
    static const unsigned small[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61,
        67, 71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137,
        139, 149, 151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199
    };
    const int ns = (int)(sizeof(small) / sizeof(small[0]));
    if (n < 2) return false;
    for (int i = 0; i < ns; ++i) {
        seq_t p = (seq_t)small[i];
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    seq_t d = n - 1;
    int s = 0;
    while (d % 2 == 0) { d /= 2; ++s; }
    for (int i = 0; i < 20; ++i) {
        seq_t b = (seq_t)small[i];
        seq_t x = A286706_powm(b, d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r) {
            x = A286706_mulm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    for (idx_t k = 1; k <= 120; ++k) {
        seq_t v = A077309_a(k);
        if (A286706_is_prime(v)) {
            ++count;
            if (count == n)
                return v;
        }
    }
    return (seq_t)0;
}
