/*
 * A145060  Cumulative sums of A031443.
 * https://oeis.org/A145060
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = Sum_{k=1..n+1} A031443(k), where A031443 is found by a
 *            brute-force search for numbers with equally many 0 and 1 bits
 *            (this matches the OEIS data, whose first term is 2+9 = 11)
 * Range:     u8 n <= 8, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A145060_sums = NULL;
static size_t A145060_cap = 0;
static size_t A145060_len = 0;
static seq_t A145060_last = 0;
static seq_t A145060_total = 0;

static unsigned int A145060_pop(seq_t v)
{
    unsigned int c = 0;
    while (v) {
        c += (unsigned int)(v & 1);
        v >>= 1;
    }
    return c;
}

static unsigned int A145060_bitlen(seq_t v)
{
    unsigned int l = 0;
    while (v) {
        v >>= 1;
        ++l;
    }
    return l;
}

static void A145060_grow(size_t need)
{
    if (need <= A145060_cap)
        return;
    size_t nc = A145060_cap ? A145060_cap * 2 : 64;
    while (nc < need)
        nc <<= 1;
    seq_t *t = mem_resize(seq_t, A145060_sums, nc);
    if (!t)
        abort();
    A145060_sums = t;
    A145060_cap = nc;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    size_t need = (size_t)n + 1;   /* partial sum of the first n+1 terms */
    while (A145060_len < need) {
        seq_t cand = A145060_last + 1;
        if (cand == A145060_last || cand == 0)
            break;
        A145060_last = cand;
        unsigned int bl = A145060_bitlen(cand);
        if (bl & 1u) {
            /* odd bit length: jump to next power of two */
            seq_t nxt = ((seq_t)1) << bl;
            if (nxt == 0)
                break;
            A145060_last = nxt - 1;
            continue;
        }
        if (2u * A145060_pop(cand) == bl) {
            A145060_total += cand;
            A145060_grow(A145060_len + 1);
            A145060_sums[A145060_len++] = A145060_total;
        }
    }
    if (A145060_len < need)
        return 0;
    return A145060_sums[need - 1];
}
