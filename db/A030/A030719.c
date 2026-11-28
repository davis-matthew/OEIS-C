/*
 * A030719  Number of new terms at stage n in the formation of A030717.
 * https://oeis.org/A030719
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of distinct values in the first list of A030717 at
 *            stage n (stage 1 starts from the list [1]); computed by direct
 *            simulation
 * Range:     u8 n <= 31, u16 n <= 210, u32 n <= 1024, u64 n <= 1024,
 *            u128 n <= 1024, big any n
 * Validated: full, pass, 1024 terms through n = 1024 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A030719_cnt = NULL;   /* frequency of each value in the first list */
static seq_t *A030719_buf = NULL;   /* snapshot of frequencies for one stage */
static size_t A030719_cap = 0;
static size_t A030719_maxv = 0;
static seq_t *A030719_res = NULL;
static size_t A030719_rescap = 0;
static size_t A030719_done = 0;

static void A030719_grow(size_t need)
{
    if (need < A030719_cap) return;
    size_t nc = A030719_cap;
    while (nc <= need) nc <<= 1;
    A030719_cnt = mem_resize(seq_t, A030719_cnt, nc);
    A030719_buf = mem_resize(seq_t, A030719_buf, nc);
    for (size_t i = A030719_cap; i < nc; ++i) A030719_cnt[i] = 0;
    A030719_cap = nc;
}

seq_t a(idx_t n)
{
    if (A030719_cnt == NULL) {
        A030719_cap = 64;
        A030719_cnt = mem_new(seq_t, A030719_cap);
        A030719_buf = mem_new(seq_t, A030719_cap);
        A030719_cnt[1] = 1;
        A030719_maxv = 1;
        A030719_rescap = 64;
        A030719_res = mem_new(seq_t, A030719_rescap);
    }
    while (A030719_done < (size_t)n) {
        size_t k = 0;
        for (size_t v = 1; v <= A030719_maxv; ++v) {
            if (A030719_cnt[v] != 0) A030719_buf[k++] = A030719_cnt[v];
        }
        for (size_t i = 0; i < k; ++i) {
            size_t c = (size_t)(long long)A030719_buf[i];
            A030719_grow(c + 1);
            A030719_cnt[c] += 1;
            if (c > A030719_maxv) A030719_maxv = c;
        }
        if (A030719_done >= A030719_rescap) {
            A030719_rescap <<= 1;
            A030719_res = mem_resize(seq_t, A030719_res, A030719_rescap);
        }
        A030719_res[A030719_done++] = (seq_t)k;
    }
    return A030719_res[(size_t)n - 1];
}
