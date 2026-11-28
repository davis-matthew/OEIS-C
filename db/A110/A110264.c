/*
 * A110264  Numbers n>1 such that A110261(n) < A110261(n-1).
 * https://oeis.org/A110264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m>1 with A110261(m) < A110261(m-1), where
 *            A110261(m) = number of distinct floor(m/i)+floor(m/j),
 *            1<=i<=j<=m; found by incremental scan with cached results
 * Range:     u8 n <= 29, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

static unsigned long long A110261_f(uint64_t n)
{
    if (n < 1) return 0;
    size_t cap = 0, sz = 0;
    uint64_t *vals = NULL;
    for (uint64_t k = 1; k <= n; ) {
        uint64_t v = n / k;
        uint64_t last = n / v;
        if (sz == cap) {
            cap = cap ? cap << 1 : 16;
            uint64_t *t = (uint64_t *)realloc(vals, cap * sizeof(uint64_t));
            if (!t) { free(vals); return 0; }
            vals = t;
        }
        vals[sz++] = v;
        k = last + 1;
    }
    size_t range = (size_t)n * 2 + 1;
    uint8_t *present = (uint8_t *)calloc(range, 1);
    if (!present) { free(vals); return 0; }
    unsigned long long count = 0;
    for (size_t i = 0; i < sz; ++i) {
        for (size_t j = i; j < sz; ++j) {
            size_t s = (size_t)(vals[i] + vals[j]);
            if (!present[s]) { present[s] = 1; ++count; }
        }
    }
    free(vals);
    free(present);
    return count;
}

static uint64_t *A110264_terms = NULL;
static size_t A110264_cnt = 0, A110264_cap = 0;
static uint64_t A110264_m = 1;
static unsigned long long A110264_prev = 0;
static int A110264_init = 0;

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (!A110264_init) {
        A110264_prev = A110261_f(1);
        A110264_m = 1;
        A110264_init = 1;
    }
    while (A110264_cnt < (size_t)n) {
        A110264_m++;
        unsigned long long cur = A110261_f(A110264_m);
        if (cur < A110264_prev) {
            if (A110264_cnt == A110264_cap) {
                A110264_cap = A110264_cap ? A110264_cap << 1 : 64;
                A110264_terms = (uint64_t *)realloc(A110264_terms, A110264_cap * sizeof(uint64_t));
            }
            A110264_terms[A110264_cnt++] = A110264_m;
        }
        A110264_prev = cur;
    }
    return (seq_t)A110264_terms[n - 1];
}
