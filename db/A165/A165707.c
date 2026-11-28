/*
 * A165707  Range and record values of A165706.
 * https://oeis.org/A165707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = A165706(0) = 1; for n>1, a(n) = A165706(A003592(n-1)),
 *            where A165706(0)=1, A165706(m) = A165706(floor(m/2)) +
 *            A165706(floor(m/5)) for m>0
 * Range:     u8 n <= 39, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static idx_t *h_list = NULL;
static size_t h_len = 0, h_cap = 0, h_i2 = 0, h_i5 = 0;

static idx_t hamming_term(idx_t k) { /* k-th (1-based) number 2^i*5^j */
    if (h_len == 0) {
        h_cap = 64;
        h_list = (idx_t *)malloc(h_cap * sizeof(idx_t));
        h_list[0] = 1;
        h_len = 1;
    }
    while (h_len < (size_t)k) {
        if (h_len == h_cap) {
            h_cap *= 2;
            h_list = (idx_t *)realloc(h_list, h_cap * sizeof(idx_t));
        }
        idx_t c2 = h_list[h_i2] * 2, c5 = h_list[h_i5] * 5;
        idx_t v = c2 < c5 ? c2 : c5;
        if (c2 == v) h_i2++;
        if (c5 == v) h_i5++;
        h_list[h_len++] = v;
    }
    return h_list[k - 1];
}

#define F_MAX 8192
static idx_t *f_keys;
static seq_t *f_vals;
static size_t f_cnt;

static seq_t f_rec(idx_t m) {
    if (m == 0) return 1;
    for (size_t i = 0; i < f_cnt; i++)
        if (f_keys[i] == m) return f_vals[i];
    seq_t r = f_rec(m / 2) + f_rec(m / 5);
    if (f_cnt < F_MAX) {
        f_keys[f_cnt] = m;
        f_vals[f_cnt] = r;
        f_cnt++;
    }
    return r;
}

static seq_t A165706_a(idx_t m) {
    f_keys = (idx_t *)malloc(F_MAX * sizeof(idx_t));
    f_vals = mem_new(seq_t, F_MAX);
    f_cnt = 0;
    seq_t r = f_rec(m);
    mem_free(f_vals);
    free(f_keys);
    return r;
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    return A165706_a(hamming_term(n - 1));
}
