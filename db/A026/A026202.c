/*
 * A026202  a(n) = (1/4)*s(n), where s(n) is the n-th multiple of 4 in
 *          A026166.
 * https://oeis.org/A026202
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1/4)*s(n), where s(n) is the n-th multiple of 4 in
 *            A026166 (computed by scanning A026166, built by its assignment
 *            rule)
 * Range:     u8 n <= 42, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A026166_cache = NULL;
static uint8_t *A026166_filled = NULL;
static size_t A026166_cap = 0;
static idx_t A026166_cur = 2;

static void A026166_ensure(size_t idx)
{
    if (A026166_cap > idx) return;
    size_t newcap = A026166_cap ? A026166_cap : 16;
    while (newcap <= idx) newcap <<= 1;
    seq_t *na = mem_resize(seq_t, A026166_cache, newcap);
    uint8_t *nf = (uint8_t *)realloc(A026166_filled, newcap * sizeof(uint8_t));
    if (!na || !nf) abort();
    for (size_t i = A026166_cap; i < newcap; ++i) nf[i] = 0;
    A026166_cache = na;
    A026166_filled = nf;
    A026166_cap = newcap;
}

static void A026166_init(void)
{
    if (A026166_cache) return;
    A026166_ensure(16);
    A026166_cache[1] = (seq_t)1;
    A026166_filled[1] = 1;
    A026166_cur = 2;
}

static seq_t A026166_a(idx_t n)
{
    A026166_init();
    A026166_ensure((size_t)n);
    while (!A026166_filled[n]) {
        idx_t h = (A026166_cur - 1) / 2;
        idx_t L = A026166_cur - h;
        idx_t R = A026166_cur + h;
        A026166_ensure((size_t)R);
        if (!A026166_filled[L]) {
            A026166_cache[L] = (seq_t)A026166_cur;
            A026166_filled[L] = 1;
        } else {
            A026166_cache[R] = (seq_t)A026166_cur;
            A026166_filled[R] = 1;
        }
        ++A026166_cur;
    }
    return A026166_cache[n];
}

static seq_t *res = NULL;
static size_t res_cnt = 0;
static size_t res_cap = 0;
static idx_t scan_idx = 1;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (res_cnt < (size_t)n) {
        seq_t v = A026166_a(scan_idx++);
        if (v % 4 == 0) {
            if (res_cnt >= res_cap) {
                size_t nc = res_cap ? res_cap * 2 : 64;
                seq_t *nr = mem_resize(seq_t, res, nc);
                if (!nr) abort();
                res = nr;
                res_cap = nc;
            }
            res[res_cnt++] = v / 4;
        }
    }
    return res[(size_t)n - 1];
}
