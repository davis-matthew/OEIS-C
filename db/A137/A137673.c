/*
 * A137673  Smallest m such that A137671(m) = n.
 * https://oeis.org/A137673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = smallest m with A137671(m) = n; found by generating
 *            A137671 (b(1)=1, b(k+1) = #{i<=k : popcount(b(i)) =
 *            popcount(b(k))}) and recording first occurrences
 * Range:     u8 n <= 81, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A137673_first = NULL; /* first index at which value v occurs */
static size_t A137673_cap = 0;
static uint64_t A137673_len = 0;
static uint64_t A137673_cur = 0;
static uint64_t A137673_freq[65];

static void A137673_ensure(uint64_t v) {
    if (v < A137673_cap) return;
    size_t nc = A137673_cap ? A137673_cap : 64;
    while (nc <= v) nc *= 2;
    uint64_t *p = (uint64_t *)realloc(A137673_first, nc * sizeof(uint64_t));
    memset(p + A137673_cap, 0, (nc - A137673_cap) * sizeof(uint64_t));
    A137673_first = p;
    A137673_cap = nc;
}

seq_t a(idx_t n) {
    if (A137673_len == 0) {
        A137673_ensure(1);
        A137673_cur = 1;
        A137673_len = 1;
        A137673_freq[1] = 1;
        A137673_first[1] = 1;
    }
    A137673_ensure((uint64_t)n);
    while (A137673_first[(uint64_t)n] == 0) {
        uint64_t nx = A137673_freq[__builtin_popcountll(A137673_cur)];
        A137673_len++;
        A137673_cur = nx;
        A137673_freq[__builtin_popcountll(nx)]++;
        A137673_ensure(nx);
        if (A137673_first[nx] == 0) A137673_first[nx] = A137673_len;
    }
    return (seq_t)A137673_first[(uint64_t)n];
}
