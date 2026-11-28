/*
 * A050133  a(n)=least k satisfying a(k)=n in A050132.
 * https://oeis.org/A050133
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k with A050132(k) = n; A050132(1)=1, A050132(k) =
 *            floor(A050132(k-1)/2) if new (not 0 or earlier), else 3k.
 *            Computed by generating A050132 until n appears
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A050133_pos = NULL;
static uint64_t A050133_cap = 0;
static uint64_t A050133_k = 0;
static uint64_t A050133_cur = 0;

static void A050133_grow(uint64_t need)
{
    if (need <= A050133_cap) return;
    uint64_t nc = need * 2 + 16;
    uint64_t *p = (uint64_t *)realloc(A050133_pos, nc * sizeof(uint64_t));
    memset(p + A050133_cap, 0, (nc - A050133_cap) * sizeof(uint64_t));
    A050133_pos = p;
    A050133_cap = nc;
}

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n;
    if (A050133_k == 0) {
        A050133_grow(16);
        A050133_pos[0] = UINT64_MAX;
        A050133_pos[1] = 1;
        A050133_k = 1;
        A050133_cur = 1;
    }
    while (t >= A050133_cap || A050133_pos[t] == 0) {
        uint64_t k = ++A050133_k;
        uint64_t cand = A050133_cur / 2;
        uint64_t val;
        A050133_grow(3 * k + 1);
        if (A050133_pos[cand] == 0) val = cand;
        else val = 3 * k;
        A050133_pos[val] = k;
        A050133_cur = val;
    }
    return (seq_t)A050133_pos[t];
}
