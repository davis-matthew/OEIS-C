/*
 * A120240  Inverse of A120239.
 * https://oeis.org/A120240
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A120239(k) = n (inverse permutation);
 *            computed by generating A120239 (floor(k/phi) if >0 and unused,
 *            else floor(k*phi)) until value n appears
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t A120240_floor_sqrt5sq(uint64_t m)
{
    unsigned __int128 t = (unsigned __int128)5 * m * m;
    uint64_t lo = 0, hi = 3 * m + 1;
    while (lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        if ((unsigned __int128)mid * mid <= t) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

static void A120240_grow(uint64_t need, unsigned char **used, uint64_t **inv, size_t *cap)
{
    if (need < *cap) return;
    size_t nc = *cap ? *cap : 64;
    while (need >= nc) nc <<= 1;
    unsigned char *u = (unsigned char *)realloc(*used, nc);
    uint64_t *v = (uint64_t *)realloc(*inv, nc * sizeof(uint64_t));
    if (!u || !v) abort();
    for (size_t i = *cap; i < nc; ++i) { u[i] = 0; v[i] = 0; }
    *used = u; *inv = v; *cap = nc;
}

seq_t a(idx_t n)
{
    static unsigned char *used = NULL;
    static uint64_t *inv = NULL;
    static size_t cap = 0;
    static uint64_t m = 0;

    if (n == 0) return 0;
    A120240_grow((uint64_t)n, &used, &inv, &cap);
    while (inv[(size_t)n] == 0) {
        ++m;
        uint64_t phi_floor = (m + A120240_floor_sqrt5sq(m)) / 2;
        uint64_t r = phi_floor - m;
        A120240_grow(phi_floor, &used, &inv, &cap);
        uint64_t chosen;
        if (r > 0 && !used[(size_t)r]) chosen = r;
        else chosen = phi_floor;
        used[(size_t)chosen] = 1;
        inv[(size_t)chosen] = m;
    }
    return (seq_t)inv[(size_t)n];
}
