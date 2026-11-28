/*
 * A005211  Record values in A005210.
 * https://oeis.org/A005211
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, nice
 * Formula:   a(n) = n-th record (strict running maximum) of A005210, where
 *            A005210(k) = |A005210(k-1) + 2*A005210(k-2) - k|, A005210(1) =
 *            A005210(2) = 1
 * Range:     u8 n <= 14, u16 n <= 136, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *rec_vals = NULL;
static idx_t rec_cnt = 0;
static idx_t rec_cap = 0;
static seq_t st_p2 = 1, st_p1 = 1, st_max = 1;
static idx_t st_idx = 2;

static void rec_push(seq_t v) {
    if (rec_vals == NULL) {
        rec_cap = 64;
        rec_vals = mem_new(seq_t, rec_cap);
    } else if (rec_cnt >= rec_cap) {
        rec_cap *= 2;
        rec_vals = mem_resize(seq_t, rec_vals, rec_cap);
    }
    rec_vals[rec_cnt++] = v;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (rec_cnt == 0) rec_push((seq_t)1);
    while (rec_cnt < n) {
        st_idx++;
        seq_t k = (seq_t)st_idx;
        seq_t sum = st_p1 + 2 * st_p2;
        seq_t v = (sum >= k) ? (sum - k) : (k - sum);
        st_p2 = st_p1;
        st_p1 = v;
        if (v > st_max) {
            st_max = v;
            rec_push(v);
        }
    }
    return rec_vals[n - 1];
}
