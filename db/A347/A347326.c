/*
 * A347326  A347738 with rows normalized by subtracting each term in a row
 *          from the first term in the row.
 * https://oeis.org/A347326
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   a(n) = T - b(n), where b = A347738 (inventory rows: counts of
 *            terms >= 0, >= 1, ... until a 0 is recorded) and T is the first
 *            term of the row of b containing index n; computed by direct
 *            generation of the rows
 * Range:     u8 n <= 388, u16 n <= 24573, u32 n <= 24573, u64 n <= 24573,
 *            u128 n <= 24573, big any n
 * Validated: full, pass, 24574 terms through n = 24573 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A347326_raw = NULL;
static seq_t *A347326_norm = NULL;
static size_t A347326_len = 0;
static size_t A347326_cap = 0;

static void A347326_push(seq_t raw, seq_t norm)
{
    if (A347326_len >= A347326_cap) {
        size_t ncap = A347326_cap ? A347326_cap * 2 : 64;
        if (A347326_raw == NULL) {
            A347326_raw = mem_new(seq_t, ncap);
            A347326_norm = mem_new(seq_t, ncap);
        } else {
            A347326_raw = mem_resize(seq_t, A347326_raw, ncap);
            A347326_norm = mem_resize(seq_t, A347326_norm, ncap);
        }
        A347326_cap = ncap;
    }
    A347326_raw[A347326_len] = raw;
    A347326_norm[A347326_len] = norm;
    A347326_len++;
}

seq_t a(idx_t n)
{
    while ((idx_t)A347326_len <= n) {
        seq_t threshold = 0;
        seq_t first = 0;
        bool is_first = true;
        size_t cur_len = A347326_len;
        while (true) {
            seq_t count = 0;
            for (size_t i = 0; i < cur_len; ++i)
                if (A347326_raw[i] >= threshold) ++count;
            if (is_first) { first = count; is_first = false; }
            A347326_push(count, first - count);
            cur_len = A347326_len;
            if (count == 0) break;
            ++threshold;
        }
    }
    return A347326_norm[(size_t)n];
}
