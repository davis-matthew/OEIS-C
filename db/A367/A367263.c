/*
 * A367263  Inverse permutation to A367262.
 * https://oeis.org/A367263
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k such that A367262(k) = n (inverse permutation);
 *            computed by generating A367262 greedily until n appears
 * Range:     u8 n <= 251, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static uint64_t *A367263_pos = NULL;   /* index+1 of value v in A367262, 0 if not yet seen */
static size_t A367263_pos_cap = 0;
static unsigned char *A367263_us = NULL; /* used prefix xors */
static size_t A367263_us_cap = 0;
static uint64_t A367263_len = 0;
static uint64_t A367263_pref = 0;
static uint64_t A367263_lo = 0;

static void A367263_grow_pos(uint64_t v)
{
    if (v < A367263_pos_cap) return;
    size_t nc = A367263_pos_cap ? A367263_pos_cap : 128;
    while (nc <= v) nc <<= 1;
    A367263_pos = (uint64_t *)realloc(A367263_pos, nc * sizeof(uint64_t));
    memset(A367263_pos + A367263_pos_cap, 0, (nc - A367263_pos_cap) * sizeof(uint64_t));
    A367263_pos_cap = nc;
}

static void A367263_grow_us(uint64_t v)
{
    if (v < A367263_us_cap) return;
    size_t nc = A367263_us_cap ? A367263_us_cap : 128;
    while (nc <= v) nc <<= 1;
    A367263_us = (unsigned char *)realloc(A367263_us, nc);
    memset(A367263_us + A367263_us_cap, 0, nc - A367263_us_cap);
    A367263_us_cap = nc;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (A367263_len == 0) {
        A367263_grow_pos(0);
        A367263_grow_us(0);
        A367263_pos[0] = 1;
        A367263_us[0] = 1;
        A367263_len = 1;
        A367263_pref = 0;
        A367263_lo = 1;
    }
    A367263_grow_pos(m);
    while (A367263_pos[m] == 0) {
        uint64_t cand = A367263_lo;
        for (;; ++cand) {
            A367263_grow_pos(cand);
            if (A367263_pos[cand]) {
                if (cand == A367263_lo) A367263_lo++;
                continue;
            }
            uint64_t nx = A367263_pref ^ cand;
            A367263_grow_us(nx);
            if (A367263_us[nx]) continue;
            A367263_us[nx] = 1;
            A367263_pos[cand] = A367263_len + 1;
            A367263_len++;
            A367263_pref = nx;
            break;
        }
    }
    return (seq_t)(A367263_pos[m] - 1);
}
