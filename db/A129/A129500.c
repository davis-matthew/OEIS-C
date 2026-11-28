/*
 * A129500  a(n) = (A116151(n+1) - A116151(n)) / A002110(n).
 * https://oeis.org/A129500
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A116151(n+1) - A116151(n)) / A002110(n); A116151(n) =
 *            sum_{i<=n} d_i*prod_{j<i} prime(j) (mixed radix CRT), so a(n) =
 *            d_{n+1}, computed with small modular arithmetic
 * Range:     u8 n <= 62, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t a129500_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = (r * b) % m;
        b = (b * b) % m;
        e >>= 1;
    }
    return r;
}

static uint64_t a129500_next_prime(uint64_t c)
{
    for (;;) {
        bool ok = true;
        uint64_t d;
        c++;
        for (d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = false; break; }
        }
        if (ok) return c;
    }
}

seq_t a(idx_t n)
{
    size_t N, i, k;
    uint64_t p[1024];
    uint64_t d[1024];
    if (n == 0 || n > 1000) return (seq_t)0;
    N = (size_t)n + 1;
    p[0] = 2;
    for (i = 1; i < N; i++) p[i] = a129500_next_prime(p[i - 1]);
    /* 0-based: d[0] = 1 (x == 1 mod 2) */
    d[0] = 1;
    for (k = 1; k < N; k++) {
        uint64_t q = p[k];
        uint64_t resid = p[k - 1] % q;
        uint64_t xm = 0, Pm = 1, prodm = 1, diff, inv;
        for (i = 0; i < k; i++) {
            /* prodm = P_i mod q (product of first i primes) */
            xm = (xm + (d[i] % q) * prodm) % q;
            prodm = (prodm * (p[i] % q)) % q;
        }
        Pm = prodm;
        diff = (resid + q - xm) % q;
        inv = a129500_powmod(Pm, q - 2, q);
        d[k] = (diff * inv) % q;
    }
    return (seq_t)d[N - 1];
}
