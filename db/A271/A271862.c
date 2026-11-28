/*
 * A271862  Inverse of A271861.
 * https://oeis.org/A271862
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = m such that A271861(m) = n (inverse permutation of
 *            A271861). Computed by simulating A271861: b(i)=i; for k=1,2,..:
 *            j=A002260(k), x=b(j), reverse b(k+1..k+x); position k+1 is final
 *            after step k, so record its value's position until n is found
 * Range:     u8 n <= 162, u16 n <= 1102, u32 n <= 1102, u64 n <= 1102,
 *            u128 n <= 1102, big any n
 * Validated: full, pass, 1102 terms through n = 1102 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *s_arr = 0;
static size_t s_cap = 0;
static uint64_t s_done = 0;
static uint64_t s_row = 1, s_col = 1;
static uint64_t *s_inv = 0;
static size_t s_icap = 0;

static void ensure_cap(size_t need)
{
    if (need <= s_cap) return;
    size_t nc = s_cap ? s_cap : 1024;
    while (nc < need) nc *= 2;
    uint64_t *p = (uint64_t *)realloc(s_arr, nc * sizeof(uint64_t));
    if (!p) abort();
    for (size_t i = s_cap; i < nc; i++) p[i] = (uint64_t)i;
    s_arr = p;
    s_cap = nc;
}

static void ensure_inv(size_t need)
{
    if (need <= s_icap) return;
    size_t nc = s_icap ? s_icap : 1024;
    while (nc < need) nc *= 2;
    uint64_t *p = (uint64_t *)realloc(s_inv, nc * sizeof(uint64_t));
    if (!p) abort();
    for (size_t i = s_icap; i < nc; i++) p[i] = 0;
    s_inv = p;
    s_icap = nc;
    /* rebuild from finalized positions 1..s_done+1 */
    for (uint64_t pos = 1; pos <= s_done + 1; pos++) {
        uint64_t v = s_arr[pos];
        if (v < s_icap) s_inv[v] = pos;
    }
}

seq_t a(idx_t n)
{
    ensure_cap(1024);
    if (s_icap == 0) {
        ensure_inv(1024);
    }
    ensure_inv((size_t)n + 2);
    while (s_inv[n] == 0) {
        uint64_t k = s_done + 1;
        uint64_t x = s_arr[s_col];
        ensure_cap((size_t)(k + x + 2));
        x = s_arr[s_col];
        uint64_t lo = k + 1, hi = k + x;
        while (lo < hi) {
            uint64_t t = s_arr[lo];
            s_arr[lo] = s_arr[hi];
            s_arr[hi] = t;
            lo++;
            hi--;
        }
        s_done = k;
        s_col++;
        if (s_col > s_row) { s_row++; s_col = 1; }
        {
            uint64_t v = s_arr[k + 1];
            if (v < s_icap) s_inv[v] = k + 1;
        }
    }
    return (seq_t)s_inv[n];
}
