/*
 * A179478  a(n) = sqrt(A073609(n+1)-A073609(n)).
 * https://oeis.org/A179478
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(A073609(n+1) - A073609(n)), where A073609(0) = 2 and
 *            A073609(n+1) is the smallest prime above A073609(n) that differs
 *            from it by a square. Computed by search: for each step, find the
 *            least k >= 1 with A073609(n) + k^2 prime
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A179478_mulmod(uint64_t x, uint64_t y, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)x * y) % m);
}

static uint64_t A179478_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    b %= m;
    while (e) {
        if (e & 1) r = A179478_mulmod(r, b, m);
        b = A179478_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

static bool A179478_isprime(uint64_t n)
{
    static const uint64_t sp[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    size_t i;
    uint64_t d, s;
    if (n < 2) return false;
    for (i = 0; i < 12; ++i) {
        if (n == sp[i]) return true;
        if (n % sp[i] == 0) return false;
    }
    d = n - 1; s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (i = 0; i < 12; ++i) {
        uint64_t x = A179478_powmod(sp[i], d, n);
        uint64_t r;
        bool comp = true;
        if (x == 1 || x == n - 1) continue;
        for (r = 1; r < s; ++r) {
            x = A179478_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t *A179478_roots = NULL;
static size_t A179478_len = 0, A179478_cap = 0;
static uint64_t A179478_p = 2;

seq_t a(idx_t n)
{
    while (A179478_len <= (size_t)n) {
        uint64_t k = 1;
        if (A179478_len == A179478_cap) {
            size_t nc = A179478_cap ? A179478_cap * 2 : 64;
            A179478_roots = (uint64_t *)realloc(A179478_roots, nc * sizeof(uint64_t));
            A179478_cap = nc;
        }
        while (!A179478_isprime(A179478_p + k * k)) k++;
        A179478_roots[A179478_len++] = k;
        A179478_p += k * k;
    }
    return (seq_t)A179478_roots[n];
}
