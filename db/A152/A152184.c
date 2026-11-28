/*
 * A152184  Primes in A119565.
 * https://oeis.org/A152184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- run the recurrence of A119565 (a(0)=1, a(1)=2, a(2)=3,
 *            a(3)=5, a(4)=7, a(5)=10; a(k) = floor(a(k-1) + 1 + a(k-2)/6) for
 *            k>=6) and keep the terms that are prime (trial division +
 *            Miller-Rabin)
 * Range:     u8 n <= 8, u16 n <= 11, u32 n <= 18, u64 n <= 23, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static const unsigned A152184_sp[46] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53, 59, 61, 67,
    71, 73, 79, 83, 89, 97, 101, 103, 107, 109, 113, 127, 131, 137, 139, 149,
    151, 157, 163, 167, 173, 179, 181, 191, 193, 197, 199
};

static int A152184_width = -1; /* bit width of seq_t, or 0 for unbounded */

static void A152184_init_width(void)
{
    if (A152184_width >= 0) return;
    seq_t x = (seq_t)1;
    int w = 0;
    while (x != (seq_t)0 && w < 400) { x <<= 1; w++; }
    A152184_width = (w >= 400) ? 0 : w;
}

/* x + y mod m, with x, y < m, no overflow */
static seq_t A152184_addm(seq_t x, seq_t y, seq_t m)
{
    seq_t t = m - y;
    if (x >= t) return x - t;
    return x + y;
}

static seq_t A152184_mulm(seq_t x, seq_t y, seq_t m, bool fast)
{
    if (fast) return (x * y) % m;
    seq_t r = (seq_t)0;
    while (y != (seq_t)0) {
        if ((y & (seq_t)1) != (seq_t)0) r = A152184_addm(r, x, m);
        x = A152184_addm(x, x, m);
        y >>= 1;
    }
    return r;
}

static seq_t A152184_powm(seq_t b, seq_t e, seq_t m, bool fast)
{
    seq_t r = (seq_t)1;
    b %= m;
    while (e != (seq_t)0) {
        if ((e & (seq_t)1) != (seq_t)0) r = A152184_mulm(r, b, m, fast);
        e >>= 1;
        if (e != (seq_t)0) b = A152184_mulm(b, b, m, fast);
    }
    return r;
}

/* SHARED_HELPER: Miller-Rabin primality test on seq_t (any width or bignum) */
static bool A152184_is_prime(seq_t n)
{
    int i;
    if (n < (seq_t)2) return false;
    for (i = 0; i < 46; i++) {
        seq_t p = (seq_t)A152184_sp[i];
        if (n == p) return true;
        if (n % p == (seq_t)0) return false;
        if (n / p < p) return true;
    }
    A152184_init_width();
    bool fast = (A152184_width == 0) ||
                ((n >> (A152184_width / 2)) == (seq_t)0);
    seq_t nm1 = n - (seq_t)1;
    seq_t d = nm1;
    int s = 0;
    while ((d & (seq_t)1) == (seq_t)0) { d >>= 1; s++; }
    for (i = 0; i < 24; i++) {
        seq_t base = (seq_t)A152184_sp[i];
        seq_t x = A152184_powm(base, d, n, fast);
        if (x == (seq_t)1 || x == nm1) continue;
        bool ok = false;
        int r;
        for (r = 1; r < s; r++) {
            x = A152184_mulm(x, x, n, fast);
            if (x == nm1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    static seq_t *found = NULL;
    static size_t cnt = 0, cap = 0;
    static idx_t idx = 0;
    static seq_t p1 = 0, p2 = 0;
    static const unsigned init[6] = {1, 2, 3, 5, 7, 10};

    if (n < 1) return (seq_t)0;
    while (cnt < (size_t)n) {
        seq_t t;
        if (idx < 6) t = (seq_t)init[(int)idx];
        else t = p1 + (seq_t)1 + p2 / (seq_t)6;
        p2 = p1;
        p1 = t;
        idx++;
        if (A152184_is_prime(t)) {
            if (cnt >= cap) {
                size_t nc = cap ? cap * 2 : 64;
                seq_t *tmp = mem_resize(seq_t, found, nc);
                if (!tmp) return (seq_t)0;
                found = tmp;
                cap = nc;
            }
            found[cnt++] = t;
        }
    }
    return found[(size_t)n - 1];
}
