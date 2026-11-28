/*
 * A159194  a(n) = sqrt(A155985(n)).
 * https://oeis.org/A159194
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = sqrt(A155985(n)); A155985: a(1)=1, then the smallest
 *            unused square not ending in 0 whose first digit is the last
 *            digit of the previous term (greedy search over roots)
 * Range:     u8 n <= 6, u16 n <= 35, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint64_t *A159194_vec[10] = {0};
static size_t A159194_len[10] = {0};
static size_t A159194_cap[10] = {0};
static size_t A159194_ptr[10] = {0};
static uint64_t A159194_k = 1;

static uint64_t *A159194_res = NULL;
static size_t A159194_rlen = 0;
static size_t A159194_rcap = 0;

static void A159194_push(int d, uint64_t v) {
    if (A159194_len[d] >= A159194_cap[d]) {
        size_t nc = A159194_cap[d] ? A159194_cap[d] * 2 : 16;
        uint64_t *p = (uint64_t *)realloc(A159194_vec[d], nc * sizeof(uint64_t));
        A159194_vec[d] = p;
        A159194_cap[d] = nc;
    }
    A159194_vec[d][A159194_len[d]++] = v;
}

static int A159194_lead(uint64_t k) {
    seq_t s = (seq_t)k * (seq_t)k;
    while (s >= 10) s /= 10;
    return (int)(long long)s;
}

static uint64_t A159194_next(int d) {
    while (A159194_ptr[d] >= A159194_len[d]) {
        if (A159194_k % 10 == 0) { ++A159194_k; continue; }
        uint64_t k = A159194_k++;
        A159194_push(A159194_lead(k), k);
    }
    return A159194_vec[d][A159194_ptr[d]++];
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (A159194_rlen == 0) {
        A159194_rcap = 64;
        A159194_res = (uint64_t *)malloc(A159194_rcap * sizeof(uint64_t));
        A159194_res[0] = 1;
        A159194_rlen = 1;
        A159194_ptr[1] = 1;
    }
    while (A159194_rlen < (size_t)n) {
        if (A159194_rlen >= A159194_rcap) {
            A159194_rcap *= 2;
            A159194_res = (uint64_t *)realloc(A159194_res, A159194_rcap * sizeof(uint64_t));
        }
        uint64_t prev = A159194_res[A159194_rlen - 1];
        int pd = (int)(prev % 10);
        int d = (pd * pd) % 10;
        A159194_res[A159194_rlen++] = A159194_next(d);
    }
    return (seq_t)A159194_res[n - 1];
}
