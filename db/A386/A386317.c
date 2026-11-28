/*
 * A386317  Integers t which satisfy 3/2 <= abundancy(t) < 2 but which are not
 *          k-deficient-perfect numbers A331627.
 * https://oeis.org/A386317
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th integer t with 3/2 <= sigma(t)/t < 2 such that 2t -
 *            sigma(t) is not a sum of distinct proper divisors of t
 *            (A331627); found by search
 * Range:     u8 n <= 48, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t *A386317_terms = NULL;
static size_t A386317_len = 0;
static size_t A386317_cap = 0;
static uint64_t A386317_tested = 1;

static void A386317_push(uint64_t v)
{
    if (A386317_len == A386317_cap) {
        size_t nc = A386317_cap ? A386317_cap * 2 : 64;
        uint64_t *p = (uint64_t *)realloc(A386317_terms, nc * sizeof(uint64_t));
        if (!p) abort();
        A386317_terms = p;
        A386317_cap = nc;
    }
    A386317_terms[A386317_len++] = v;
}

static bool A386317_test(uint64_t t)
{
    uint64_t sg = 0;
    for (uint64_t d = 1; d * d <= t; ++d) {
        if (t % d == 0) {
            sg += d;
            uint64_t e = t / d;
            if (e != d) sg += e;
        }
    }
    if (2 * sg < 3 * t || sg >= 2 * t) return false;
    uint64_t defect = 2 * t - sg;           /* > 0 */
    size_t target = (size_t)defect;
    unsigned char *dp = (unsigned char *)calloc(target + 1, 1);
    if (!dp) abort();
    dp[0] = 1;
    for (uint64_t d = 1; d * d <= t; ++d) {
        if (t % d != 0) continue;
        uint64_t ds[2];
        int k = 0;
        ds[k++] = d;
        if (t / d != d) ds[k++] = t / d;
        for (int i = 0; i < k; ++i) {
            uint64_t v = ds[i];
            if (v == t || v > defect) continue;
            size_t sd = (size_t)v;
            for (size_t s = target; s >= sd; --s) {
                if (dp[s - sd]) dp[s] = 1;
            }
        }
    }
    bool ok = dp[target] != 0;
    free(dp);
    return !ok;
}

seq_t a(idx_t n)
{
    while ((idx_t)A386317_len < n) {
        ++A386317_tested;
        if (A386317_test(A386317_tested))
            A386317_push(A386317_tested);
    }
    return (seq_t)A386317_terms[n - 1];
}
