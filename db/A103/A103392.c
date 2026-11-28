/*
 * A103392  Semiprimes in A103372.
 * https://oeis.org/A103392
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = n-th distinct term of A103372 that is a semiprime
 *            (search), where A103372: b(k) = b(k-4) + b(k-5), b(1) = b(2) =
 *            b(3) = b(4) = b(5) = 1
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t A103392_mulmod(uint64_t x, uint64_t y, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)x * y) % m);
}

static uint64_t A103392_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = A103392_mulmod(r, b, m);
        b = A103392_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

/* SHARED_HELPER: deterministic Miller-Rabin primality test for uint64_t */
static bool A103392_isprime_u64(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = A103392_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = A103392_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static bool A103392_semiprime_u64(uint64_t m)
{
    if (m < 4) return false;
    if (m % 2 == 0) return A103392_isprime_u64(m / 2);
    for (uint64_t d = 3; d <= m / d / d; d += 2) {
        if (m % d == 0) return A103392_isprime_u64(m / d);
    }
    /* no factor <= cbrt(m): m has at most two prime factors */
    return !A103392_isprime_u64(m);
}

static bool A103392_isprime_seq(seq_t m)
{
    if (m < 2) return false;
    if (m % 2 == 0) return m == 2;
    for (seq_t d = 3; d <= m / d; d += 2)
        if (m % d == 0) return false;
    return true;
}

static bool A103392_semiprime_seq(seq_t m)
{
    if (m < 4) return false;
    if (m % 2 == 0) return A103392_isprime_seq(m / 2);
    for (seq_t d = 3; d <= m / d / d; d += 2) {
        if (m % d == 0) return A103392_isprime_seq(m / d);
    }
    return !A103392_isprime_seq(m);
}

static bool A103392_semiprime(seq_t m)
{
    seq_t t = m;
    t >>= 16; t >>= 16; t >>= 16; t >>= 16;
    if (t == 0) return A103392_semiprime_u64((uint64_t)m);
    return A103392_semiprime_seq(m);
}

seq_t a(idx_t n)
{
    static seq_t *res = NULL;
    static idx_t cnt = 0, cap = 0;
    static seq_t w[5];
    static seq_t prev;
    static bool init = false;

    if (!init) {
        for (int i = 0; i < 5; i++) w[i] = (seq_t)1;
        prev = (seq_t)1;
        init = true;
    }
    while (cnt < n) {
        seq_t nv = w[0] + w[1];
        w[0] = w[1]; w[1] = w[2]; w[2] = w[3]; w[3] = w[4]; w[4] = nv;
        if (nv == prev) continue;
        prev = nv;
        if (A103392_semiprime(nv)) {
            if (cnt >= cap) {
                idx_t nc = cap ? cap * 2 : 64;
                seq_t *tmp = (res == NULL) ? mem_new(seq_t, nc)
                                           : mem_resize(seq_t, res, nc);
                if (tmp == NULL) return (seq_t)0;
                res = tmp;
                cap = nc;
            }
            res[cnt++] = nv;
        }
    }
    return res[n - 1];
}
