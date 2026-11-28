/*
 * A330576  Inverse permutation to A330530.
 * https://oeis.org/A330576
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A330530(k) = n; computed by generating the
 *            greedy A330530 sequence until n appears
 * Range:     u8 n <= 166, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static idx_t *pos_arr = NULL;   /* pos_arr[v] = index where value v appears (0 if not yet) */
static size_t pos_cap = 0;
static idx_t gen_len = 0;
static idx_t gen_prev = 0;
static idx_t nx_all = 1, nx_even = 2, nx_m4 = 4;

static void pos_ensure(idx_t v)
{
    if ((size_t)v < pos_cap) return;
    size_t nc = pos_cap ? pos_cap : 1024;
    while ((size_t)v >= nc) nc *= 2;
    idx_t *t = (idx_t *)realloc(pos_arr, nc * sizeof(idx_t));
    if (!t) abort();
    memset(t + pos_cap, 0, (nc - pos_cap) * sizeof(idx_t));
    pos_arr = t;
    pos_cap = nc;
}

static void gen_step(void)
{
    idx_t cand;
    if (gen_len == 0) {
        pos_ensure(8);
        pos_arr[1] = 1;
        gen_len = 1;
        gen_prev = 1;
        nx_all = 2;
        return;
    }
    if ((gen_prev & 3) == 0) cand = nx_all;
    else if (gen_prev & 1) cand = nx_m4;
    else cand = nx_even;
    pos_ensure(cand + 8);
    gen_len++;
    pos_arr[cand] = gen_len;
    gen_prev = cand;
    pos_pe: ;
    while (pos_arr[nx_all]) { nx_all++; pos_ensure(nx_all + 8); }
    while (pos_arr[nx_even]) { nx_even += 2; pos_ensure(nx_even + 8); }
    while (pos_arr[nx_m4]) { nx_m4 += 4; pos_ensure(nx_m4 + 8); }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (gen_len == 0) gen_step();
    pos_ensure(n + 8);
    while (pos_arr[n] == 0) gen_step();
    return (seq_t)pos_arr[n];
}
