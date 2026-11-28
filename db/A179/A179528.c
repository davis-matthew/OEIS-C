/*
 * A179528  Number of terms of A083207 that are not greater than n.
 * https://oeis.org/A179528
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{k <= n : k is a Zumkeller number (A083207)}; computed
 *            by direct test and prefix counts
 * Range:     u8 n <= 1147, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static bool A179528_is_zum(uint64_t n)
{
    if (n < 6) return false;
    uint64_t *divs = (uint64_t *)malloc(sizeof(uint64_t) * 2 * 2048 + 16);
    size_t cap = 4096, cnt = 0;
    unsigned __int128 sigma = 0;
    for (uint64_t i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            uint64_t j = n / i;
            if (cnt + 2 > cap) {
                cap *= 2;
                divs = (uint64_t *)realloc(divs, cap * sizeof(uint64_t));
            }
            divs[cnt++] = i;
            sigma += i;
            if (j != i) { divs[cnt++] = j; sigma += j; }
        }
    }
    bool res = false;
    if ((sigma & 1) == 0 && sigma >= (unsigned __int128)2 * n) {
        uint64_t t = (uint64_t)(sigma / 2) - n;
        if (t == 0) res = true;
        else {
            unsigned char *dp = (unsigned char *)calloc((size_t)t + 1, 1);
            dp[0] = 1;
            for (size_t k = 0; k < cnt && !dp[t]; ++k) {
                uint64_t d = divs[k];
                if (d >= n || d > t) continue;
                for (uint64_t s = t; s >= d; --s) {
                    if (dp[s - d]) dp[s] = 1;
                }
            }
            res = dp[t] != 0;
            free(dp);
        }
    }
    free(divs);
    return res;
}

static uint32_t *A179528_pref = NULL;
static uint64_t A179528_done = 0;
static uint64_t A179528_cap = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A179528_done) {
        if (n + 1 > A179528_cap) {
            uint64_t nc = A179528_cap ? A179528_cap : 1024;
            while (nc < n + 1) nc *= 2;
            A179528_pref = (uint32_t *)realloc(A179528_pref, nc * sizeof(uint32_t));
            A179528_cap = nc;
            if (A179528_done == 0) A179528_pref[0] = 0;
        }
        for (uint64_t k = A179528_done + 1; k <= n; ++k) {
            A179528_pref[k] = A179528_pref[k - 1] + (A179528_is_zum(k) ? 1u : 0u);
        }
        A179528_done = n;
    }
    return (seq_t)A179528_pref[n];
}
