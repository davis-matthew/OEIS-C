/*
 * A129968  a(n) = sum of digits of A061909(n).
 * https://oeis.org/A129968
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = digit sum of A061909(n), where A061909 lists skinny
 *            numbers (no carries when squared); found by DFS over decimal
 *            digits, then sorted
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

#define A129968_MAXLEN 10

static uint8_t A129968_dig[A129968_MAXLEN];
static uint64_t A129968_res[40000];
static size_t A129968_cnt = 0;
static bool A129968_built = false;

static int A129968_cmp(const void *x, const void *y)
{
    uint64_t p = *(const uint64_t *)x, q = *(const uint64_t *)y;
    return p < q ? -1 : (p > q ? 1 : 0);
}

static bool A129968_valid(size_t len)
{
    for (size_t k = 0; k + 1 < 2 * len; ++k) {
        int sum = 0;
        for (size_t i = 0; i < len; ++i) {
            if (i > k) break;
            size_t j = k - i;
            if (j >= len) continue;
            sum += A129968_dig[i] * A129968_dig[j];
        }
        if (sum > 9) return false;
    }
    return true;
}

static void A129968_dfs(size_t len)
{
    if (len > 0 && A129968_dig[len - 1] != 0) {
        uint64_t v = 0;
        for (size_t i = len; i-- > 0;) v = v * 10 + A129968_dig[i];
        A129968_res[A129968_cnt++] = v;
    }
    if (len == A129968_MAXLEN) return;
    for (int d = 0; d <= 9; ++d) {
        A129968_dig[len] = (uint8_t)d;
        if (!A129968_valid(len + 1)) continue;
        A129968_dfs(len + 1);
    }
}

seq_t a(idx_t n)
{
    if (!A129968_built) {
        A129968_dfs(0);
        qsort(A129968_res, A129968_cnt, sizeof(uint64_t), A129968_cmp);
        A129968_built = true;
    }
    if (n == 0 || n > (idx_t)A129968_cnt) return (seq_t)0;
    uint64_t v = A129968_res[(size_t)n - 1];
    unsigned s = 0;
    while (v) { s += (unsigned)(v % 10); v /= 10; }
    return (seq_t)s;
}
