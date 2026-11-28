/*
 * A343402  Numbers k such that A260815(k) > A260815(k-1)+1.
 * https://oeis.org/A343402
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Let A = A260815 (A(2) = 3, A(k) = A(k-1) + gcd(k,
 *            A(k-1))^2). After a jump at m, A(k) = A(k-1) + 1 until the first
 *            k > m with gcd(k, A(m) - m - 1) > 1. So a(n+1) is the smallest k
 *            > a(n) sharing a prime factor with D = A(a(n)) - a(n) - 1,
 *            starting from m = 2, A(2) = 3. That k is found by...
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 14, u64 n <= 22, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

#ifdef __cplusplus
#include <type_traits>
typedef std::conditional<std::is_class<seq_t>::value, seq_t, unsigned __int128>::type A343402_W;
#define A343402_BIG (std::is_class<seq_t>::value)
#else
typedef unsigned __int128 A343402_W;
#define A343402_BIG 0
#endif
typedef A343402_W W;

static seq_t *A343402_terms = NULL;
static size_t A343402_cnt = 0, A343402_cap = 0;
static bool A343402_init = false;
static W A343402_m, A343402_A;

static W A343402_gcd(W a, W b)
{
    while (b != 0) { W t = a % b; a = b; b = t; }
    return a;
}

static W A343402_mm(W x, W y, W n)
{
    if (A343402_BIG || (n >> 64) == 0) return x * y % n;
    W r = 0;
    for (int i = 15; i >= 0; i--) {
        W b = (y >> (8 * i)) & 255;
        r = (r << 8) % n;
        r = (r + (x * b) % n) % n;
    }
    return r;
}

static W A343402_pow(W b, W e, W n)
{
    W r = 1;
    b = b % n;
    while (e > 0) {
        if ((e & 1) != 0) r = A343402_mm(r, b, n);
        b = A343402_mm(b, b, n);
        e >>= 1;
    }
    return r;
}

static bool A343402_isprime(W n)
{
    static const unsigned bases[20] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71};
    if (n < 2) return false;
    for (int i = 0; i < 20; i++) {
        W p = (W)bases[i];
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    W d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 20; i++) {
        W x = A343402_pow((W)bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A343402_mm(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static W A343402_rho(W n)
{
    if (n % 2 == 0) return 2;
    for (unsigned c0 = 1;; c0++) {
        W c = (W)c0;
        W y = 2, x = 2, ys = 2, q = 1, g = 1;
        unsigned long long r = 1, M = 128;
        do {
            x = y;
            for (unsigned long long i = 0; i < r; i++)
                y = (A343402_mm(y, y, n) + c) % n;
            unsigned long long k = 0;
            do {
                ys = y;
                unsigned long long lim = (M < r - k) ? M : (r - k);
                for (unsigned long long i = 0; i < lim; i++) {
                    y = (A343402_mm(y, y, n) + c) % n;
                    W df = (x > y) ? (x - y) : (y - x);
                    q = A343402_mm(q, df, n);
                }
                g = A343402_gcd(q, n);
                k += M;
            } while (k < r && g == 1);
            r *= 2;
        } while (g == 1);
        if (g == n) {
            do {
                ys = (A343402_mm(ys, ys, n) + c) % n;
                W df = (x > ys) ? (x - ys) : (ys - x);
                g = A343402_gcd(df, n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

static void A343402_cand(W p, W m, W *best, bool *have)
{
    W k = (m / p + 1) * p;
    if (!*have || k < *best) { *best = k; *have = true; }
}

static void A343402_factor(W n, W m, W *best, bool *have)
{
    if (n <= 1) return;
    if (A343402_isprime(n)) { A343402_cand(n, m, best, have); return; }
    W d = A343402_rho(n);
    A343402_factor(d, m, best, have);
    A343402_factor(n / d, m, best, have);
}

static W A343402_next(W m, W D)
{
    if (D == 0) return m + 1;
    bool have = false;
    W best = 0;
    W R = D;
    for (idx_t p = 2; p < 2000 && R > 1; p++) {
        W pw = (W)p;
        if (R % pw == 0) {
            A343402_cand(pw, m, &best, &have);
            while (R % pw == 0) R /= pw;
        }
    }
    if (have) {
        /* any better k lies in (m, best): scan directly */
        for (W k = m + 1; k < best; k++)
            if (A343402_gcd(k, D) > 1) return k;
        return best;
    }
    A343402_factor(R, m, &best, &have);
    return best;
}

seq_t a(idx_t n)
{
    if (!A343402_init) {
        A343402_m = 2;
        A343402_A = 3;
        A343402_init = true;
    }
    while (A343402_cnt < (size_t)n) {
        W m = A343402_m;
        W D = A343402_A - m - 1;
        W k = A343402_next(m, D);
        W Aprev = A343402_A + (k - 1 - m);
        W g = A343402_gcd(k, Aprev);
        A343402_A = Aprev + g * g;
        A343402_m = k;

        if (A343402_cnt >= A343402_cap) {
            size_t nc = A343402_cap ? A343402_cap * 2 : 32;
            seq_t *tmp;
            if (A343402_terms == NULL) tmp = mem_new(seq_t, nc);
            else tmp = mem_resize(seq_t, A343402_terms, nc);
            if (tmp == NULL) abort();
            A343402_terms = tmp;
            A343402_cap = nc;
        }
        A343402_terms[A343402_cnt++] = (seq_t)k;
    }
    return A343402_terms[n - 1];
}
