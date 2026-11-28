/*
 * A112990  Inverse of A089088.
 * https://oeis.org/A112990
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (1-based) of n in A089088; computed by
 *            generating A089088 until n appears
 * Range:     u8 n <= 148, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *pos_tab = NULL;
static size_t pos_cap = 0;
static uint64_t pos_len = 0;
static uint64_t cur_comp = 4;

static bool inv_is_prime(uint64_t x)
{
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void inv_emit(uint64_t v)
{
    if (v >= pos_cap) {
        size_t nc = pos_cap ? pos_cap : 64;
        while (nc <= v) nc *= 2;
        uint64_t *t = (uint64_t *)realloc(pos_tab, nc * sizeof(uint64_t));
        if (!t) exit(EXIT_FAILURE);
        for (size_t i = pos_cap; i < nc; ++i) t[i] = 0;
        pos_tab = t;
        pos_cap = nc;
    }
    pos_len++;
    pos_tab[v] = pos_len;
}

seq_t a(idx_t n)
{
    if (pos_len == 0) {
        inv_emit(1);
        inv_emit(2);
    }
    uint64_t k = (uint64_t)n;
    while (k >= pos_cap || pos_tab[k] == 0) {
        uint64_t c = cur_comp;
        inv_emit(c);
        if ((c & 1) == 0) {
            uint64_t p = c >> 1;
            if (p > 2 && inv_is_prime(p)) inv_emit(p);
        }
        do { ++cur_comp; } while (inv_is_prime(cur_comp));
    }
    return (seq_t)pos_tab[k];
}
