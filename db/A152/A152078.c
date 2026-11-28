/*
 * A152078  Numbers a(n) for which A000695(a(n)) = A077718(n).
 * https://oeis.org/A152078
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 such that A000695(m), i.e. m's binary digits
 *            read in base 4, is prime (search with Miller-Rabin)
 * Range:     u8 n <= 33, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned __int128 a152078_u128;

static uint64_t a152078_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((a152078_u128)a * b) % m);
}

static uint64_t a152078_powmod(uint64_t a, uint64_t e, uint64_t m)
{
    uint64_t r = 1;
    a %= m;
    while (e) {
        if (e & 1) r = a152078_mulmod(r, a, m);
        a = a152078_mulmod(a, a, m);
        e >>= 1;
    }
    return r;
}

static bool a152078_isprime(uint64_t n)
{
    static const uint64_t bases[12] = {2,3,5,7,11,13,17,19,23,29,31,37};
    if (n < 2) return false;
    for (int i = 0; i < 12; i++) {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; s++; }
    for (int i = 0; i < 12; i++) {
        uint64_t x = a152078_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; r++) {
            x = a152078_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static uint64_t a152078_val(uint64_t m)
{
    uint64_t v = 0, p = 1;
    while (m) {
        if (m & 1) v += p;
        p *= 4;
        m >>= 1;
    }
    return v;
}

static uint64_t *a152078_cache = NULL;
static size_t a152078_len = 0, a152078_cap = 0;
static uint64_t a152078_next = 1;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    while (a152078_len < (size_t)n) {
        if (a152078_isprime(a152078_val(a152078_next))) {
            if (a152078_len == a152078_cap) {
                size_t nc = a152078_cap ? a152078_cap * 2 : 64;
                uint64_t *p = (uint64_t *)realloc(a152078_cache, nc * sizeof(uint64_t));
                if (!p) abort();
                a152078_cache = p;
                a152078_cap = nc;
            }
            a152078_cache[a152078_len++] = a152078_next;
        }
        a152078_next++;
    }
    return (seq_t)a152078_cache[n - 1];
}
