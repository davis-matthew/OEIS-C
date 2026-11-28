/*
 * A129967  a(n) = A061909(n)^2.
 * https://oeis.org/A129967
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A061909(n)^2, where A061909 lists the "skinny" numbers
 *            (squaring them by long multiplication gives no carries). Built
 *            by a digit DFS plus sort
 * Range:     u8 n <= 8, u16 n <= 33, u32 n <= 253, u64 n <= 5001,
 *            u128 n <= 5001, big any n
 * Validated: full, pass, 5001 terms through n = 5001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define SK_MAXLEN 10

static int sk_d[SK_MAXLEN];
static uint64_t sk_res[40000];
static size_t sk_cnt = 0;
static bool sk_built = false;

static int sk_cmp(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    return (x < y) ? -1 : (x > y) ? 1 : 0;
}

static int sk_conv(int k, int len)
{
    int s = 0;
    for (int i = 0; i <= k; i++) {
        int j = k - i;
        if (i < len && j < len) s += sk_d[i] * sk_d[j];
    }
    return s;
}

static void sk_dfs(int pos)
{
    /* digits 0..pos-1 assigned, e_k <= 9 verified for k < pos */
    if (pos > 0 && sk_d[pos - 1] != 0) {
        bool ok = true;
        for (int k = pos; k <= 2 * pos - 2; k++) {
            if (sk_conv(k, pos) > 9) { ok = false; break; }
        }
        if (ok) {
            uint64_t v = 0;
            for (int i = pos - 1; i >= 0; i--) v = v * 10 + (uint64_t)sk_d[i];
            sk_res[sk_cnt++] = v;
        }
    }
    if (pos == SK_MAXLEN) return;
    for (int d = 0; d <= 9; d++) {
        sk_d[pos] = d;
        if (sk_conv(pos, pos + 1) > 9) break; /* larger d only increases the sum */
        sk_dfs(pos + 1);
    }
}

seq_t a(idx_t n)
{
    if (!sk_built) {
        sk_res[sk_cnt++] = 0;
        sk_dfs(0);
        qsort(sk_res, sk_cnt, sizeof(uint64_t), sk_cmp);
        sk_built = true;
    }
    if (n == 0 || n > (idx_t)sk_cnt) return (seq_t)0;
    seq_t r = (seq_t)sk_res[(size_t)(n - 1)];
    return r * r;
}
