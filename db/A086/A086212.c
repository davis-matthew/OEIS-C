/*
 * A086212  Primes in A071998.
 * https://oeis.org/A086212
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th prime in A071998, found by a search: for m = 1, 2,
 *            ... compute A071998(m) = A007088(A007088(m)) and test it with
 *            Miller-Rabin (deterministic bases for values below 3.3*10^24,
 *            extended base set above)
 * Range:     u8 none, u16 none, u32 n <= 1, u64 n <= 1, u128 n <= 7,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static seq_t A071998_a(idx_t n)
{
    seq_t d1 = 0;
    if (n != 0) {
        idx_t len1 = 0;
        idx_t t = n;
        while (t) {
            ++len1;
            t >>= 1;
        }
        for (idx_t i = len1; i--; ) {
            seq_t bit = (seq_t)((n >> (unsigned long long)i) & 1);
            d1 = d1 * (seq_t)10 + bit;
        }
    }
    seq_t d2 = 0;
    if (d1 != 0) {
        idx_t len2 = 0;
        seq_t t2 = d1;
        while (t2) {
            ++len2;
            t2 >>= 1;
        }
        for (idx_t i = len2; i--; ) {
            seq_t bit = (seq_t)((d1 >> (unsigned long long)i) & 1);
            d2 = d2 * (seq_t)10 + bit;
        }
    }
    return d2;
}

static int A086212_width = 0;      /* bit width of seq_t, >= 256 means big */
static bool A086212_big = false;
static seq_t A086212_lim = 0;      /* products of values below lim fit */

static void A086212_init(void)
{
    if (A086212_width) return;
    seq_t t = 1;
    int w = 0;
    while (w < 256 && t != 0) {
        t = t * 2;
        ++w;
    }
    A086212_width = w;
    A086212_big = (w >= 256);
    if (!A086212_big) {
        A086212_lim = 1;
        A086212_lim <<= (w / 2);
    }
}

static seq_t A086212_addm(seq_t x, seq_t y, seq_t m)
{
    seq_t r = m - y;
    if (x >= r) return x - r;
    return x + y;
}

static seq_t A086212_mulm(seq_t a, seq_t b, seq_t m)
{
    a %= m;
    b %= m;
    if (A086212_big || m <= A086212_lim) return a * b % m;
    seq_t r = 0;
    while (b > 0) {
        if ((b & 1) != 0) r = A086212_addm(r, a, m);
        a = A086212_addm(a, a, m);
        b >>= 1;
    }
    return r;
}

static seq_t A086212_powm(seq_t b, seq_t e, seq_t m)
{
    seq_t r = 1;
    b %= m;
    while (e > 0) {
        if ((e & 1) != 0) r = A086212_mulm(r, b, m);
        b = A086212_mulm(b, b, m);
        e >>= 1;
    }
    return r % m;
}

static const unsigned A086212_primes[25] = {
    2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47,
    53, 59, 61, 67, 71, 73, 79, 83, 89, 97
};

static bool A086212_is_prime(seq_t v)
{
    if (v < 2) return false;
    for (int i = 0; i < 25; ++i) {
        seq_t p = (seq_t)A086212_primes[i];
        if (v == p) return true;
        if (v % p == 0) return false;
    }
    seq_t d = v - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        ++s;
    }
    seq_t vm1 = v - 1;
    for (int i = 0; i < 25; ++i) {
        seq_t x = A086212_powm((seq_t)A086212_primes[i], d, v);
        if (x == 1 || x == vm1) continue;
        bool ok = false;
        for (int r = 1; r < s; ++r) {
            x = A086212_mulm(x, x, v);
            if (x == vm1) { ok = true; break; }
        }
        if (!ok) return false;
    }
    return true;
}

static idx_t *A086212_found = 0;
static idx_t A086212_cnt = 0;
static idx_t A086212_cap = 0;
static idx_t A086212_next = 1;

seq_t a(idx_t n)
{
    A086212_init();
    while (A086212_cnt < n) {
        idx_t m = A086212_next++;
        if ((m & 1) == 0) continue;   /* even m gives an even value > 2 */
        seq_t v = A071998_a(m);
        if (A086212_is_prime(v)) {
            if (A086212_cnt == A086212_cap) {
                idx_t nc = A086212_cap ? A086212_cap * 2 : 64;
                idx_t *p = (idx_t *)realloc(A086212_found, (size_t)nc * sizeof(idx_t));
                if (!p) break;
                A086212_found = p;
                A086212_cap = nc;
            }
            A086212_found[A086212_cnt++] = m;
        }
    }
    if (n == 0 || n > A086212_cnt) return (seq_t)0;
    return A071998_a(A086212_found[n - 1]);
}
