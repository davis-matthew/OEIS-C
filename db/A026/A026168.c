/*
 * A026168  Numbers k such that A026166(j) < A026166(k) for all j < k.
 * https://oeis.org/A026168
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A026166(j) < A026166(k) for all j < k
 *            (left-to-right records of A026166); computed by scanning
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef seq_t seq_t;
typedef idx_t idx_t;

static seq_t *A026166_cache  = NULL;
static uint8_t *A026166_fill = NULL;
static idx_t A026166_cap     = 0;
static idx_t A026166_cur     = 2;

static void A026166_ensure(idx_t idx)
{
    if (A026166_cap > idx) return;
    size_t newcap = A026166_cap ? (size_t)A026166_cap : 16;
    while (newcap <= (size_t)idx) newcap <<= 1;
    seq_t *na = mem_resize(seq_t, A026166_cache, newcap);
    uint8_t *nf = (uint8_t *)realloc(A026166_fill, newcap * sizeof(uint8_t));
    if (!na || !nf) abort();
    for (size_t i = A026166_cap; i < newcap; ++i) nf[i] = 0;
    A026166_cache = na;
    A026166_fill = nf;
    A026166_cap = (idx_t)newcap;
}

static void A026166_init(void)
{
    if (A026166_cache) return;
    size_t initial = 16;
    A026166_cache = mem_new(seq_t, initial);
    A026166_fill = (uint8_t *)calloc(initial, sizeof(uint8_t));
    if (!A026166_cache || !A026166_fill) abort();
    A026166_cap = (idx_t)initial;
    A026166_cache[1] = (seq_t)1;
    A026166_fill[1] = 1;
    A026166_cur = 2;
}

static seq_t A026166_a(idx_t n)
{
    if (n == 0) return 0;
    A026166_init();
    A026166_ensure(n);
    while (!A026166_fill[n]) {
        idx_t h = (A026166_cur - 1) / 2;
        idx_t L = A026166_cur - h;
        idx_t R = A026166_cur + h;
        A026166_ensure(L);
        A026166_ensure(R);
        if (!A026166_fill[L]) {
            A026166_cache[L] = (seq_t)A026166_cur;
            A026166_fill[L] = 1;
        } else {
            A026166_cache[R] = (seq_t)A026166_cur;
            A026166_fill[R] = 1;
        }
        ++A026166_cur;
    }
    return A026166_cache[n];
}

static idx_t *rec_list = NULL;
static size_t rec_cnt = 0, rec_cap = 0;
static idx_t scanned = 0;
static seq_t rec_max = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (rec_cnt < (size_t)n) {
        idx_t k = scanned + 1;
        seq_t v = A026166_a(k);
        if (k == 1 || rec_max < v) {
            rec_max = v;
            if (rec_cnt == rec_cap) {
                size_t nc = rec_cap ? rec_cap * 2 : 64;
                idx_t *nl = (idx_t *)realloc(rec_list, nc * sizeof(idx_t));
                if (!nl) abort();
                rec_list = nl;
                rec_cap = nc;
            }
            rec_list[rec_cnt++] = k;
        }
        scanned = k;
    }
    return (seq_t)rec_list[n - 1];
}
