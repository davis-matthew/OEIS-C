/*
 * A350553  a(n) is the smallest number k for which A000120(k) = A000120(k') =
 *          n, or -1 if no such k exists, where k' is the arithmetic
 *          derivative of k (A003415).
 * https://oeis.org/A350553
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = smallest k with A000120(k) = A000120(A003415(k)) = n;
 *            search over k with n set bits in increasing order (Gosper's
 *            hack), k' computed by factoring with trial division,
 *            Miller-Rabin and Pollard rho
 * Range:     u8 n <= 6, u16 n <= 13, u32 n <= 29, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

typedef unsigned __int128 A350553_u128;

static uint64_t A350553_mm(uint64_t a, uint64_t b, uint64_t m) {
    return (uint64_t)((A350553_u128)a * b % m);
}

static uint64_t A350553_pw(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A350553_mm(r, b, m);
        b = A350553_mm(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A350553_isp(uint64_t n) {
    static const uint64_t bs[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n % bs[i] == 0) return n == bs[i];
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = A350553_pw(bs[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A350553_mm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t A350553_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static uint64_t A350553_rho(uint64_t n) {
    if ((n & 1) == 0) return 2;
    for (uint64_t c = 1;; c++) {
        uint64_t x = 2, y = 2, d = 1;
        while (d == 1) {
            x = (A350553_mm(x, x, n) + c) % n;
            y = (A350553_mm(y, y, n) + c) % n;
            y = (A350553_mm(y, y, n) + c) % n;
            d = A350553_gcd(x > y ? x - y : y - x, n);
        }
        if (d != n) return d;
    }
}

/* sum of K/p over prime factors p of m (with multiplicity) */
static uint64_t A350553_dsum(uint64_t K, uint64_t m) {
    if (m == 1) return 0;
    if (A350553_isp(m)) return K / m;
    uint64_t d = A350553_rho(m);
    return A350553_dsum(K, d) + A350553_dsum(K, m / d);
}

static uint64_t A350553_deriv(uint64_t k) {
    if (k < 2) return 0;
    uint64_t res = 0, m = k;
    for (uint64_t p = 2; p < 1000 && p * p <= m; p += (p == 2 ? 1 : 2)) {
        while (m % p == 0) {
            res += k / p;
            m /= p;
        }
    }
    if (m > 1) res += A350553_dsum(k, m);
    return res;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (n > 62) return (seq_t)0;
    uint64_t x = (((uint64_t)1) << n) - 1;
    for (;;) {
        uint64_t d = A350553_deriv(x);
        if (__builtin_popcountll(d) == (int)n) return (seq_t)x;
        uint64_t c = x & (~x + 1);
        uint64_t r = x + c;
        x = (((r ^ x) >> 2) / c) | r;
    }
}
