/*
 * A235873  Primes in the tribonacci-like sequence, A141523.
 * https://oeis.org/A235873
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th prime in A141523, where A141523: b(0)=3,
 *            b(1)=1, b(2)=1, b(k)=b(k-1)+b(k-2)+b(k-3); each term is tested
 *            with trial division then Miller-Rabin
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 10, u64 n <= 15, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static const unsigned A235873_small_primes[] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67, 71,
    73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149, 151,
    157, 163, 167, 173, 179, 181, 191, 193, 197, 199
};
#define A235873_NSMALL (sizeof(A235873_small_primes) / sizeof(A235873_small_primes[0]))

static int A235873_mode = -1;      /* 0 = fixed width, 1 = arbitrary precision */
static seq_t A235873_half_limit;   /* fixed width: 2^(bits/2) */

static void A235873_init(void)
{
    if (A235873_mode >= 0) return;
    seq_t z = (seq_t)0;
    seq_t m1 = z - 1;
    if (m1 > z) {
        unsigned bits = 0;
        seq_t t = m1;
        while (t > 0) { t >>= 1; ++bits; }
        A235873_half_limit = (seq_t)1 << (bits / 2);
        A235873_mode = 0;
    } else {
        A235873_mode = 1;
    }
}

static seq_t A235873_addmod(seq_t x, seq_t y, seq_t m)
{
    seq_t r = m - y;
    if (x >= r) return x - r;
    return x + y;
}

static seq_t A235873_mulmod(seq_t x, seq_t y, seq_t m)
{
    if (A235873_mode == 1 || m <= A235873_half_limit) return (x * y) % m;
    seq_t r = (seq_t)0;
    while (y > 0) {
        if ((y & 1) != 0) r = A235873_addmod(r, x, m);
        x = A235873_addmod(x, x, m);
        y >>= 1;
    }
    return r;
}

static seq_t A235873_powmod(seq_t b, seq_t e, seq_t m)
{
    seq_t r = (seq_t)1 % m;
    b = b % m;
    while (e > 0) {
        if ((e & 1) != 0) r = A235873_mulmod(r, b, m);
        e >>= 1;
        if (e > 0) b = A235873_mulmod(b, b, m);
    }
    return r;
}

static bool A235873_is_prime(seq_t m)
{
    if (m < 2) return false;
    for (size_t i = 0; i < A235873_NSMALL; ++i) {
        seq_t p = (seq_t)A235873_small_primes[i];
        if (m == p) return true;
        if (m % p == 0) return false;
    }
    /* m has no factor <= 199; if 199^2 > m it is prime */
    if ((seq_t)199 > m / (seq_t)199) return true;

    seq_t d = m - 1;
    unsigned s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }

    /* first 20 primes as bases: deterministic far beyond 2^64 */
    for (size_t i = 0; i < 20; ++i) {
        seq_t base = (seq_t)A235873_small_primes[i];
        seq_t x = A235873_powmod(base, d, m);
        if (x == 1 || x == m - 1) continue;
        bool comp = true;
        for (unsigned r = 1; r < s; ++r) {
            x = A235873_mulmod(x, x, m);
            if (x == m - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    A235873_init();

    seq_t t0 = (seq_t)3;
    seq_t t1 = (seq_t)1;
    seq_t t2 = (seq_t)1;
    idx_t count = 0;

    if (A235873_is_prime(t0)) { ++count; if (count == n) return t0; }
    if (A235873_is_prime(t1)) { ++count; if (count == n) return t1; }
    if (A235873_is_prime(t2)) { ++count; if (count == n) return t2; }

    for (;;) {
        seq_t t3 = t0 + t1 + t2;
        t0 = t1;
        t1 = t2;
        t2 = t3;
        if (A235873_is_prime(t3)) {
            ++count;
            if (count == n) return t3;
        }
    }
}
