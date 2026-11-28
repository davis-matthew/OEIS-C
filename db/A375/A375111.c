/*
 * A375111  a(n) = A375110(n) mod A375110(n+1).
 * https://oeis.org/A375111
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A375110(n) mod A375110(n+1), where A375110 is built
 *            greedily by search (smallest next value m with unused pair (a(n)
 *            mod m, m))
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t **A375110_masks = NULL;
static size_t     A375110_cap   = 0;
static seq_t     *A375110_seq   = NULL;
static size_t     A375110_scap  = 0;
static size_t     A375110_len   = 0;

static void A375110_ensure_masks(size_t need)
{
    if (need <= A375110_cap) return;
    size_t new_cap = A375110_cap ? A375110_cap : 16;
    while (new_cap < need) new_cap <<= 1;
    uint64_t **p = (uint64_t **)realloc(A375110_masks, new_cap * sizeof(uint64_t *));
    if (!p) abort();
    memset(p + A375110_cap, 0, (new_cap - A375110_cap) * sizeof(uint64_t *));
    A375110_masks = p;
    A375110_cap = new_cap;
}

static void A375110_ensure_seq(size_t req)
{
    if (req <= A375110_scap) return;
    size_t new_cap = A375110_scap ? A375110_scap : 16;
    while (new_cap < req) new_cap <<= 1;
    seq_t *p = mem_resize(seq_t, A375110_seq, new_cap);
    if (!p) abort();
    A375110_seq = p;
    A375110_scap = new_cap;
}

static seq_t A375110_a(idx_t n)
{
    while (A375110_len < (size_t)n) {
        if (A375110_len == 0) {
            A375110_ensure_seq(1);
            A375110_seq[0] = (seq_t)1;
            A375110_len = 1;
            continue;
        }
        seq_t current = A375110_seq[A375110_len - 1];
        for (uint64_t cand = 1; ; ++cand) {
            seq_t cand_t = (seq_t)cand;
            size_t r = (size_t)(current % cand_t);
            if (cand >= A375110_cap) A375110_ensure_masks((size_t)cand + 1);
            if (!A375110_masks[cand]) {
                size_t words = (size_t)((cand + 63u) >> 6);
                uint64_t *bits = (uint64_t *)calloc(words, sizeof(uint64_t));
                if (!bits) abort();
                A375110_masks[cand] = bits;
            }
            size_t wi = r >> 6;
            uint64_t bit = (uint64_t)1 << (r & 63u);
            if ((A375110_masks[cand][wi] & bit) == 0) {
                A375110_masks[cand][wi] |= bit;
                A375110_ensure_seq(A375110_len + 1);
                A375110_seq[A375110_len] = cand_t;
                ++A375110_len;
                break;
            }
        }
    }
    return A375110_seq[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    seq_t next = A375110_a(n + 1);
    seq_t cur = A375110_a(n);
    return cur % next;
}
