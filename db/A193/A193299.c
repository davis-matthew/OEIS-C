/*
 * A193299  Gica-Panaitopol sequence A193298 sorted.
 * https://oeis.org/A193299
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   sort of A193298; A193298: a(1)=1, a(n+1)=2*a(n) if a(n)<=n, else
 *            a(n)-1. Computed by generating the trajectory, reversing each
 *            descending run (runs occupy increasing intervals)
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 97 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A193299_s = NULL;
static idx_t A193299_cap = 0;
static idx_t A193299_len = 0;
static idx_t A193299_cnt = 0;
static idx_t A193299_runstart = 0;
static idx_t A193299_i = 0;
static seq_t A193299_v;

static void A193299_push(seq_t x) {
    if (A193299_len >= A193299_cap) {
        idx_t nc = A193299_cap ? A193299_cap * 2 : 64;
        seq_t *t = mem_resize(seq_t, A193299_s, nc);
        if (!t) abort();
        A193299_s = t;
        A193299_cap = nc;
    }
    A193299_s[A193299_len++] = x;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (A193299_i == 0) {
        A193299_i = 1;
        A193299_v = 1;
        A193299_push(A193299_v);
    }
    while (A193299_cnt < n) {
        if (A193299_v <= (seq_t)A193299_i) {
            idx_t lo = A193299_runstart, hi = A193299_len - 1;
            while (lo < hi) {
                seq_t tmp = A193299_s[lo];
                A193299_s[lo] = A193299_s[hi];
                A193299_s[hi] = tmp;
                lo++;
                hi--;
            }
            A193299_cnt = A193299_len;
            A193299_runstart = A193299_len;
            A193299_v = A193299_v * 2;
        } else {
            A193299_v = A193299_v - 1;
        }
        A193299_i++;
        A193299_push(A193299_v);
    }
    return A193299_s[n - 1];
}
