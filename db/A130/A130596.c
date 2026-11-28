/*
 * A130596  Partial sums of skinny numbers (A061909).
 * https://oeis.org/A130596
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} s(k), where s(k) is the k-th skinny number
 *            (A061909: squaring by long multiplication has no carries, i.e.
 *            all convolution sums of the decimal digits are <= 9); skinny
 *            numbers are found by a pruned digit DFS
 * Range:     u8 n <= 12, u16 n <= 81, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A130596_MAXLEN 13

static int A130596_dg[A130596_MAXLEN];
static uint64_t *A130596_vals = 0;
static size_t A130596_cnt = 0, A130596_cap = 0;
static bool A130596_built = false;

static int A130596_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return p < q ? -1 : (p > q ? 1 : 0);
}

static bool A130596_valid(int len)
{
    for (int k = 0; k <= 2 * len - 2; ++k) {
        int s = 0;
        for (int i = 0; i < len; ++i) {
            int j = k - i;
            if (j < 0 || j >= len) continue;
            s += A130596_dg[i] * A130596_dg[j];
        }
        if (s > 9) return false;
    }
    return true;
}

static void A130596_dfs(int len)
{
    if (len > 0 && A130596_dg[len - 1] != 0) {
        uint64_t v = 0;
        for (int i = len - 1; i >= 0; --i) v = v * 10 + (uint64_t)A130596_dg[i];
        if (A130596_cnt == A130596_cap) {
            A130596_cap = A130596_cap ? A130596_cap * 2 : 1024;
            A130596_vals = (uint64_t *)realloc(A130596_vals, A130596_cap * sizeof(uint64_t));
        }
        A130596_vals[A130596_cnt++] = v;
    }
    if (len == A130596_MAXLEN) return;
    for (int d = 0; d <= 9; ++d) {
        A130596_dg[len] = d;
        if (!A130596_valid(len + 1)) continue;
        A130596_dfs(len + 1);
    }
}

seq_t a(idx_t n)
{
    if (!A130596_built) {
        A130596_dfs(0);
        qsort(A130596_vals, A130596_cnt, sizeof(uint64_t), A130596_cmp);
        A130596_built = true;
    }
    seq_t s = 0;
    for (idx_t i = 0; i < n && i < (idx_t)A130596_cnt; ++i)
        s += (seq_t)A130596_vals[i];
    return s;
}
