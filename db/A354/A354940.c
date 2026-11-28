/*
 * A354940  Square array A(n, k) = A354930(n, k)/n, read by falling
 *          antidiagonals.
 * https://oeis.org/A354940
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, changed
 * Formula:   a(n) = A354930(i, j)/i with (i,j) the n-th position read by
 *            falling antidiagonals; computed by search over multiples of i
 * Range:     u8 n <= 415, u16 n <= 10011, u32 n <= 10011, u64 n <= 10011,
 *            u128 n <= 10011, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t A354940_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void A354940_factor(uint64_t n, uint64_t *mods, size_t *cnt) {
    size_t c = 0;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint64_t pe = 1;
            while (n % p == 0) { n /= p; pe *= p; }
            mods[c++] = pe;
        }
    }
    if (n > 1) mods[c++] = n;
    *cnt = c;
}

static int64_t A354940_egcd(int64_t a, int64_t b, int64_t *x, int64_t *y) {
    int64_t x0 = 1, y0 = 0, x1 = 0, y1 = 1;
    while (b != 0) {
        int64_t q = a / b;
        int64_t t = a % b;
        a = b; b = t;
        t = x0 - q * x1; x0 = x1; x1 = t;
        t = y0 - q * y1; y0 = y1; y1 = t;
    }
    *x = x0; *y = y0;
    return a;
}

static uint64_t A354940_modinv(uint64_t a, uint64_t mod) {
    int64_t x, y;
    A354940_egcd((int64_t)a, (int64_t)mod, &x, &y);
    x %= (int64_t)mod;
    if (x < 0) x += (int64_t)mod;
    return (uint64_t)x;
}

static uint64_t A354940_crt(uint64_t r, uint64_t m, uint64_t a, uint64_t mp) {
    uint64_t inv = A354940_modinv(m % mp, mp);
    uint64_t diff = (a + mp - (r % mp)) % mp;
    uint64_t k = (diff * inv) % mp;
    return r + m * k;
}

static uint64_t A354940_A345992(uint64_t nn) {
    if (nn == 0) return 0;
    uint64_t mods[16];
    size_t k;
    A354940_factor(nn, mods, &k);
    uint64_t best = nn;
    size_t total = (size_t)1 << k;
    for (size_t mask = 0; mask < total; ++mask) {
        uint64_t r = 0, mod = 1;
        for (size_t i = 0; i < k; ++i) {
            uint64_t mi = mods[i];
            uint64_t ai = (mask & ((size_t)1 << i)) ? (mi - 1) : 0;
            r = A354940_crt(r, mod, ai, mi);
            mod *= mi;
        }
        uint64_t cand = (r == 0) ? nn : r;
        if (cand < best) best = cand;
    }
    return A354940_gcd(nn, best);
}

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    uint64_t d = 1;
    while (d * (d + 1) / 2 < N) d++;
    uint64_t i = N - d * (d - 1) / 2;   /* row */
    uint64_t col = d + 1 - i;           /* column */
    uint64_t cnt = 0, m = 0;
    while (cnt < col) {
        m++;
        if (A354940_A345992(i * m) == i) cnt++;
    }
    return (seq_t)m;
}
