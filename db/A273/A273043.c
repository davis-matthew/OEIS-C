/*
 * A273043  Discriminator of sequence A001566.
 * https://oeis.org/A273043
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the first n terms of A001566 (3, 7, 47,
 *            ... with c(0)=3, c(m)=c(m-1)^2-2) are pairwise incongruent mod
 *            k; found by search over k >= n
 * Range:     u8 n <= 50, u16 n <= 9757, u32 n <= 9731, u64 n <= 9749,
 *            u128 n <= 9815, big n <= 9728
 * Validated: full, timeout, 9728 terms through n = 9728 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A273043_st = 0;
static uint64_t A273043_cap = 0;
static uint32_t A273043_stamp = 0;

seq_t a(idx_t n) {
    uint64_t k = (uint64_t)n;
    if (k < 1) k = 1;
    for (;; k++) {
        if (k + 1 > A273043_cap) {
            uint64_t nc = (k + 1) * 2;
            free(A273043_st);
            A273043_st = (uint32_t *)calloc((size_t)nc, sizeof(uint32_t));
            A273043_cap = nc;
            A273043_stamp = 0;
        }
        A273043_stamp++;
        if (A273043_stamp == 0) {
            for (uint64_t i = 0; i < A273043_cap; i++) A273043_st[i] = 0;
            A273043_stamp = 1;
        }
        uint64_t v = 3 % k;
        uint64_t sub = 2 % k;
        bool ok = true;
        for (idx_t i = 0; i < n; i++) {
            if (A273043_st[v] == A273043_stamp) { ok = false; break; }
            A273043_st[v] = A273043_stamp;
            uint64_t t = (v * v) % k;
            v = (t + k - sub) % k;
        }
        if (ok) return (seq_t)k;
    }
}
