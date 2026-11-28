/*
 * A249720  a(n) = 2 * A249719(n).
 * https://oeis.org/A249720
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*A249719(n); a(n) is the n-th N with A249733(N) odd (N
 *            is always even). Found by scanning even N, using the parity of
 *            A249733(N) from a base-3 borrow DP
 * Range:     u8 n <= 64, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

/* Parity (as uint64 wrapping count, parity preserved) of A249733(n) */
static uint64_t A249733_cnt(uint64_t n)
{
    if (n == 0) return 0;
    int digits[64];
    size_t L = 0;
    uint64_t t = n;
    while (t > 0) { digits[L++] = (int)(t % 3); t /= 3; }
    uint64_t dp[2][3], ndp[2][3];
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j) dp[i][j] = 0;
    dp[0][0] = 1;
    for (size_t pos = 0; pos < L; ++pos) {
        int d = digits[pos];
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 3; ++j) ndp[i][j] = 0;
        for (int bi = 0; bi < 2; ++bi)
            for (int bor = 0; bor < 3; ++bor) {
                uint64_t cur = dp[bi][bor];
                if (cur == 0) continue;
                for (int k = 0; k <= 2; ++k) {
                    int diff = d - k - bi;
                    int nb, nbor;
                    if (diff >= 0) { nb = 0; nbor = bor; }
                    else { nb = 1; nbor = bor + 1; if (nbor > 2) nbor = 2; }
                    ndp[nb][nbor] += cur;
                }
            }
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 3; ++j) dp[i][j] = ndp[i][j];
    }
    return dp[0][2];
}

static uint64_t *A249720_cache = NULL;
static size_t A249720_count = 0;
static size_t A249720_cap = 0;
static uint64_t A249720_next = 1; /* next m to test, N = 2m */

seq_t a(idx_t n)
{
    size_t need = (size_t)n;
    while (A249720_count < need) {
        uint64_t N = 2 * A249720_next;
        A249720_next++;
        if (A249733_cnt(N) & 1) {
            if (A249720_count == A249720_cap) {
                size_t nc = A249720_cap ? A249720_cap * 2 : 1024;
                A249720_cache = (uint64_t *)realloc(A249720_cache, nc * sizeof(uint64_t));
                A249720_cap = nc;
            }
            A249720_cache[A249720_count++] = N;
        }
    }
    return (seq_t)A249720_cache[need - 1];
}
