/*
 * A255059  Positions n where A255054(n) is odd.
 * https://oeis.org/A255059
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th s >= 0 (s = A255054 index) such that A255054(s) is
 *            odd, where A255054(s) = number of k needing exactly s steps of x
 *            -> x - (number of binary runs of x) to reach 0; computed by
 *            sieve over k up to a bound that is doubled until sufficient
 * Range:     u8 n <= 116, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *pos_list = NULL;
static size_t pos_cnt = 0;

static void build_positions(uint64_t L) {
    uint32_t *steps = (uint32_t*)malloc((L + 1) * sizeof(uint32_t));
    uint32_t *cnt = (uint32_t*)calloc(L + 1, sizeof(uint32_t));
    uint64_t smax = L / 200;
    free(pos_list);
    pos_list = (uint32_t*)malloc((smax + 2) * sizeof(uint32_t));
    pos_cnt = 0;
    steps[0] = 0;
    cnt[0] = 1;
    for (uint64_t k = 1; k <= L; k++) {
        uint64_t x = k ^ (k >> 1);
        uint32_t r = 0;
        while (x) { r += (uint32_t)(x & 1); x >>= 1; }
        steps[k] = steps[k - r] + 1;
        cnt[steps[k]]++;
    }
    for (uint64_t s = 0; s <= smax; s++) {
        if (cnt[s] & 1) pos_list[pos_cnt++] = (uint32_t)s;
    }
    free(steps);
    free(cnt);
}

static uint64_t cur_limit = 0;

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (pos_cnt < (size_t)n || cur_limit == 0) {
        uint64_t L = cur_limit ? cur_limit : 1u << 16;
        uint64_t need = ((uint64_t)n + 8) * 400;
        while (L < need) L <<= 1;
        for (;;) {
            build_positions(L);
            cur_limit = L;
            if (pos_cnt >= (size_t)n) break;
            L <<= 1;
        }
    }
    return (seq_t)pos_list[n - 1];
}
