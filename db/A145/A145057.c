/*
 * A145057  First differences of A031443.
 * https://oeis.org/A145057
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(n) = A031443(n) - A031443(n-1) with A031443(0) = 0; A031443 =
 *            numbers with equal count of 0's and 1's in binary, found by
 *            search
 * Range:     u8 n <= 49, u16 n <= 8788, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A145057_cache = NULL;
static size_t A145057_len = 0;
static size_t A145057_cap = 0;
static uint64_t A145057_next = 1;

static void A145057_push(seq_t v)
{
    if (A145057_len == A145057_cap) {
        size_t nc = A145057_cap ? A145057_cap * 2 : 256;
        seq_t *t = mem_resize(seq_t, A145057_cache, nc);
        if (!t) abort();
        A145057_cache = t;
        A145057_cap = nc;
    }
    A145057_cache[A145057_len++] = v;
}

static void A145057_extend(size_t need)
{
    while (A145057_len < need) {
        uint64_t c = A145057_next++;
        unsigned bits = 0, ones = 0;
        uint64_t t = c;
        while (t) {
            bits++;
            ones += (unsigned)(t & 1u);
            t >>= 1;
        }
        if ((bits & 1u) == 0 && 2u * ones == bits)
            A145057_push((seq_t)c);
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    A145057_extend((size_t)n);
    seq_t cur = A145057_cache[(size_t)n - 1];
    seq_t prev = (n == 1) ? (seq_t)0 : A145057_cache[(size_t)n - 2];
    return cur - prev;
}
