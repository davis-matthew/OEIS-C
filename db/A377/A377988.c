/*
 * A377988  a(n) = A359550(A003415(A276085(n))), where A359550 is
 *          multiplicative with a(p^e) = 1 if p > e, otherwise 0, A003415 is
 *          the arithmetic derivative, and A276085 is fully additive with a(p)
 *          = p#/p.
 * https://oeis.org/A377988
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A359550(A003415(A276085(n))), where A276085(n) = Sum_{p^e
 *            || n} e*(p#/p), A003415(m) = Sum_{q^f || m} f*m/q (full
 *            factorization of m via trial division, Miller-Rabin and
 *            Pollard-Brent rho), and A359550(D) = 1 iff no prime p has p^p |
 *            D
 * Range:     u8 n <= 33, u16 n <= 45, u32 n <= 73, u64 n <= 133,
 *            u128 n <= 130, big n <= 297
 * Validated: full, mismatch, 345 terms through n = 345 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static bool A377988_small_prime(uint64_t q)
{
    if (q < 2) return false;
    for (uint64_t d = 2; d * d <= q; ++d)
        if (q % d == 0) return false;
    return true;
}

static bool A377988_bounded(void)
{
    seq_t z = 0;
    z -= 1;
    return z > 0;
}

static seq_t A377988_addm(seq_t a, seq_t b, seq_t m)
{
    /* a, b < m */
    if (a >= m - b) return a - (m - b);
    return a + b;
}

static seq_t A377988_mulm(seq_t a, seq_t b, seq_t m)
{
    if (!A377988_bounded()) return (a * b) % m;
    seq_t r = 0;
    a %= m;
    b %= m;
    while (b > 0) {
        if ((b & 1) != 0) r = A377988_addm(r, a, m);
        a = A377988_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A377988_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    r %= m;
    b %= m;
    while (e > 0) {
        if ((e & 1) != 0) r = A377988_mulm(r, b, m);
        b = A377988_mulm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A377988_is_prime(seq_t n)
{
    static const unsigned bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; ++i) {
        if (n == (seq_t)bases[i]) return true;
        if (n % (seq_t)bases[i] == 0) return false;
    }
    seq_t d = n - 1;
    unsigned s = 0;
    while (d % 2 == 0) { d /= 2; ++s; }
    for (int i = 0; i < 12; ++i) {
        seq_t x = A377988_powm((seq_t)bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (unsigned r = 1; r < s; ++r) {
            x = A377988_mulm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static seq_t A377988_f(seq_t y, seq_t c, seq_t n)
{
    return A377988_addm(A377988_mulm(y, y, n), c, n);
}

static seq_t A377988_absdiff(seq_t x, seq_t y)
{
    return x > y ? x - y : y - x;
}

/* Pollard-Brent rho; returns a nontrivial factor, or 0 on failure */
static seq_t A377988_rho(seq_t n)
{
    if (n % 2 == 0) return 2;
    for (unsigned c0 = 1; c0 < 20; ++c0) {
        seq_t c = (seq_t)c0;
        seq_t y = 2, x = 2, ys = 2, q = 1, g = 1;
        uint64_t r = 1, m = 128;
        bool gaveup = false;
        do {
            x = y;
            for (uint64_t i = 0; i < r; ++i) y = A377988_f(y, c, n);
            uint64_t k = 0;
            do {
                ys = y;
                uint64_t lim = (m < r - k) ? m : (r - k);
                for (uint64_t i = 0; i < lim; ++i) {
                    y = A377988_f(y, c, n);
                    q = A377988_mulm(q, A377988_absdiff(x, y), n);
                }
                g = gcd(q, n);
                k += m;
            } while (k < r && g == 1);
            r *= 2;
            if (r > ((uint64_t)1 << 24)) { gaveup = true; break; }
        } while (g == 1);
        if (gaveup) return 0;
        if (g == n) {
            uint64_t guard = 0;
            do {
                ys = A377988_f(ys, c, n);
                g = gcd(A377988_absdiff(x, ys), n);
                if (++guard > ((uint64_t)1 << 25)) break;
            } while (g == 1);
        }
        if (g != n && g != 1) return g;
    }
    return 0;
}

static void A377988_factor_rec(seq_t n, seq_t *list, size_t *cnt, size_t cap)
{
    if (n <= 1 || *cnt >= cap) return;
    if (A377988_is_prime(n)) { list[(*cnt)++] = n; return; }
    seq_t d = A377988_rho(n);
    if (d == 0) { list[(*cnt)++] = n; return; }
    A377988_factor_rec(d, list, cnt, cap);
    A377988_factor_rec(n / d, list, cnt, cap);
}

/* A276085(n): sum over p^e || n of e * (product of primes < p) */
static seq_t A377988_A276085(uint64_t n)
{
    seq_t result = 0;
    uint64_t m = n;
    for (uint64_t p = 2; m > 1; ++p) {
        if (p * p > m) p = m;
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; ++e; }
            seq_t prod = 1;
            for (uint64_t q = 2; q < p; ++q)
                if (A377988_small_prime(q)) prod *= (seq_t)q;
            result += (seq_t)e * prod;
        }
    }
    return result;
}

/* Arithmetic derivative with full factorization */
static seq_t A377988_A003415(seq_t m)
{
    if (m <= 1) return 0;
    seq_t rem = m;
    seq_t d = 0;
    for (uint64_t p = 2; p <= 20000; ++p) {
        seq_t sp = (seq_t)p;
        if ((uint64_t)sp != p) break;
        if (rem / sp < sp) break;
        if (rem % sp == 0) {
            seq_t e = 0;
            while (rem % sp == 0) { rem /= sp; ++e; }
            d += (m / sp) * e;
        }
    }
    if (rem > 1) {
        size_t cap = 512, cnt = 0;
        seq_t *list = mem_new(seq_t, cap);
        A377988_factor_rec(rem, list, &cnt, cap);
        for (size_t i = 0; i < cnt; ++i) {
            bool seen = false;
            for (size_t j = 0; j < i; ++j)
                if (list[j] == list[i]) { seen = true; break; }
            if (seen) continue;
            seq_t q = list[i];
            seq_t e = 0;
            seq_t t = rem;
            while (t % q == 0) { t /= q; ++e; }
            d += (m / q) * e;
        }
        mem_free(list);
    }
    return d;
}

/* A359550(D) for D >= 1: 1 iff no prime p with p^p | D */
static seq_t A377988_A359550(seq_t D)
{
    if (D == 0) return 0;
    for (seq_t p = 2; ; ++p) {
        seq_t pw = 1;
        bool big = false;
        for (seq_t i = 0; i < p; ++i) {
            if (pw > D / p) { big = true; break; }
            pw *= p;
        }
        if (big) break;
        if (D % pw == 0) return 0;
    }
    return 1;
}

seq_t a(idx_t n)
{
    if (n <= 1) return 0;
    seq_t m = A377988_A276085((uint64_t)n);
    seq_t D = A377988_A003415(m);
    return A377988_A359550(D);
}
