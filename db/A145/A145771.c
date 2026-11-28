/*
 * A145771  Record values in A046641.
 * https://oeis.org/A145771
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A046641(A145772(n)); search: scan k=1,2,..., compute
 *            A046641(k) (smallest m with p(m) divisible by k) and keep strict
 *            record values
 * Range:     u8 n <= 13, u16 n <= 44, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A046641_m(uint64_t n)
{
    if (n <= 1) return 1;
    size_t cap = 1024;
    uint64_t *p = (uint64_t *)malloc(cap * sizeof(uint64_t));
    if (!p) return 0;
    p[0] = 1 % n;
    for (uint64_t m = 1;; ++m) {
        if (m >= cap) {
            cap <<= 1;
            uint64_t *t = (uint64_t *)realloc(p, cap * sizeof(uint64_t));
            if (!t) { free(p); return 0; }
            p = t;
        }
        int64_t sum = 0;
        for (uint64_t k = 1;; ++k) {
            uint64_t g1 = k * (3 * k - 1) / 2;
            if (g1 > m) break;
            uint64_t g2 = g1 + k;
            int64_t term = (int64_t)p[m - g1];
            if (g2 <= m) term += (int64_t)p[m - g2];
            if (k & 1) sum += term; else sum -= term;
        }
        int64_t r = sum % (int64_t)n;
        if (r < 0) r += (int64_t)n;
        p[m] = (uint64_t)r;
        if (r == 0) { free(p); return m; }
    }
}

static uint64_t *A145771_rec = 0;
static size_t A145771_cnt = 0, A145771_cap = 0;
static uint64_t A145771_k = 0, A145771_best = 0;

seq_t a(idx_t n)
{
    while (A145771_cnt < (size_t)n) {
        A145771_k++;
        uint64_t v = A046641_m(A145771_k);
        if (v > A145771_best) {
            A145771_best = v;
            if (A145771_cnt >= A145771_cap) {
                size_t nc = A145771_cap ? A145771_cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(A145771_rec, nc * sizeof(uint64_t));
                if (!t) return (seq_t)0;
                A145771_rec = t;
                A145771_cap = nc;
            }
            A145771_rec[A145771_cnt++] = v;
        }
    }
    return (seq_t)A145771_rec[n - 1];
}
