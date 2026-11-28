/*
 * A309734  Inverse permutation to A309668.
 * https://oeis.org/A309734
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = m such that A309668(m) = n; A309668(m) = least positive
 *            floor(2^k/m) (k>=0) not already used. Computed by generating
 *            A309668 until n appears
 * Range:     u8 n <= 11, u16 n <= 138, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/pow2.h"

static idx_t *inv_pos = NULL;
static size_t inv_cap = 0;
static idx_t inv_gen = 0;

static void inv_ensure(idx_t v)
{
    if (inv_pos == NULL) {
        inv_cap = 1024;
        inv_pos = (idx_t *)calloc(inv_cap, sizeof(idx_t));
        if (!inv_pos) abort();
    }
    if ((idx_t)inv_cap <= v) {
        size_t nc = inv_cap;
        while ((idx_t)nc <= v) nc <<= 1;
        idx_t *t = (idx_t *)realloc(inv_pos, nc * sizeof(idx_t));
        if (!t) abort();
        memset(t + inv_cap, 0, (nc - inv_cap) * sizeof(idx_t));
        inv_pos = t;
        inv_cap = nc;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    inv_ensure(n);
    while (inv_pos[n] == 0) {
        idx_t i = ++inv_gen;
        idx_t k = 0;
        while (1) {
            seq_t val = pow2(k) / (seq_t)i;
            if (val != (seq_t)0) {
                idx_t v = (idx_t)val;
                inv_ensure(v);
                if (inv_pos[v] == 0) {
                    inv_pos[v] = i;
                    break;
                }
            }
            ++k;
        }
    }
    return (seq_t)inv_pos[n];
}
