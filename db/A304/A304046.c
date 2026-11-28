/*
 * A304046  Numbers k such that A001156(k) is divisible by k.
 * https://oeis.org/A304046
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th k >= 1 such that k divides A001156(k) (partitions of
 *            k into squares); found by a search using exact multi-limb
 *            coin-change DP
 * Range:     u8 n <= 2, u16 n <= 10, u32 n <= 12, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#define A304046_LIMBS 6

static uint64_t *A304046_found = NULL;
static size_t A304046_cnt = 0;
static uint64_t A304046_limit = 0;

static void A304046_search(uint64_t N) {
    size_t total = (size_t)(N + 1) * A304046_LIMBS;
    uint64_t *dp = (uint64_t *)calloc(total, sizeof(uint64_t));
    if (!dp) return;
    dp[0] = 1;
    for (uint64_t m = 1; m * m <= N; m++) {
        uint64_t sq = m * m;
        for (uint64_t i = sq; i <= N; i++) {
            uint64_t *d = dp + (size_t)i * A304046_LIMBS;
            const uint64_t *s = dp + (size_t)(i - sq) * A304046_LIMBS;
            uint64_t carry = 0;
            for (int j = 0; j < A304046_LIMBS; j++) {
                uint64_t t = d[j] + s[j];
                uint64_t c1 = t < d[j];
                uint64_t t2 = t + carry;
                c1 |= (t2 < t);
                d[j] = t2;
                carry = c1;
            }
        }
    }
    free(A304046_found);
    A304046_found = (uint64_t *)malloc(sizeof(uint64_t) * 1024);
    A304046_cnt = 0;
    for (uint64_t k = 1; k <= N; k++) {
        const uint64_t *d = dp + (size_t)k * A304046_LIMBS;
        unsigned __int128 rem = 0;
        for (int j = A304046_LIMBS - 1; j >= 0; j--) {
            unsigned __int128 cur = (rem << 64) | d[j];
            rem = cur % k;
        }
        if (rem == 0 && A304046_cnt < 1024) A304046_found[A304046_cnt++] = k;
    }
    free(dp);
    A304046_limit = N;
}

seq_t a(idx_t n) {
    if (A304046_limit == 0) A304046_search(200000);
    while ((uint64_t)n > A304046_cnt && A304046_limit < 800000) {
        A304046_search(A304046_limit * 2);
    }
    if (n >= 1 && (uint64_t)n <= A304046_cnt) return (seq_t)A304046_found[n - 1];
    return (seq_t)0;
}
