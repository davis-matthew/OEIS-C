/*
 * A354939  Row 9 of A354940: Numbers k for which A345992(k) = 9, divided by
 *          9.
 * https://oeis.org/A354939
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th k >= 1 such that A345992(9*k) = 9, where
 *            A345992(m) = gcd(m, smallest x >= 1 with m | x*(x+1)) (found by
 *            CRT over the prime-power factors of m)
 * Range:     u8 n <= 54, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t A354939_gcd(uint64_t a, uint64_t b) {
    while (b != 0) {
        uint64_t t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static int64_t A354939_egcd(int64_t a, int64_t b, int64_t *x, int64_t *y) {
    int64_t x0 = 1, y0 = 0, x1 = 0, y1 = 1;
    while (b != 0) {
        int64_t q = a / b, t = a % b;
        a = b; b = t;
        t = x0 - q * x1; x0 = x1; x1 = t;
        t = y0 - q * y1; y0 = y1; y1 = t;
    }
    *x = x0; *y = y0;
    return a;
}

static uint64_t A354939_inv(uint64_t a, uint64_t mod) {
    int64_t x, y;
    if (mod == 1) return 0;
    A354939_egcd((int64_t)a, (int64_t)mod, &x, &y);
    x %= (int64_t)mod;
    if (x < 0) x += (int64_t)mod;
    return (uint64_t)x;
}

static uint64_t A354939_crt(uint64_t r, uint64_t m, uint64_t a, uint64_t mp) {
    uint64_t inv = A354939_inv(m % mp, mp);
    uint64_t diff = (a + mp - (r % mp)) % mp;
    uint64_t k = (uint64_t)(((unsigned __int128)diff * inv) % mp);
    return r + m * k;
}

/* A345992 for native n */
static uint64_t A354939_A345992(uint64_t nn) {
    uint64_t pm[20];
    size_t k = 0;
    uint64_t n = nn;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint64_t pe = 1;
            while (n % p == 0) { n /= p; pe *= p; }
            pm[k++] = pe;
        }
    }
    if (n > 1) pm[k++] = n;
    uint64_t best = nn;
    size_t total = (size_t)1 << k;
    for (size_t mask = 0; mask < total; ++mask) {
        uint64_t r = 0, mod = 1;
        for (size_t i = 0; i < k; ++i) {
            uint64_t ai = (mask & ((size_t)1 << i)) ? (pm[i] - 1) : 0;
            r = A354939_crt(r, mod, ai, pm[i]);
            mod *= pm[i];
        }
        uint64_t c = (r == 0) ? nn : r;
        if (c < best) best = c;
    }
    return A354939_gcd(nn, best);
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t t = 0;
    while (count < (uint64_t)n) {
        ++t;
        if (A354939_A345992(9 * t) == 9) ++count;
    }
    return (seq_t)t;
}
