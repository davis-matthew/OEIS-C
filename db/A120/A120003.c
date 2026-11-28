/*
 * A120003  Partial sums of A119999.
 * https://oeis.org/A120003
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A119999(k), where A119999(k) counts
 *            partitions of k into parts that are decimal substrings of k
 *            (computed by coin-change DP)
 * Range:     u8 n <= 59, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A119999_a(idx_t n) {
    idx_t parts[24];
    idx_t part_cnt = 0;

    idx_t tmp = n;
    unsigned digit_rev[24];
    idx_t rev_len = 0;
    if (tmp == 0) {
        digit_rev[0] = 0;
        rev_len = 1;
    } else {
        while (tmp > 0) {
            digit_rev[rev_len++] = (unsigned)(tmp % 10);
            tmp /= 10;
        }
    }
    unsigned digit[24];
    for (idx_t i = 0; i < rev_len; ++i)
        digit[i] = digit_rev[rev_len - 1 - i];
    idx_t len = rev_len;

    for (idx_t start = 0; start < len; ++start) {
        idx_t val = 0;
        for (idx_t end = start; end < len; ++end) {
            val = val * 10 + digit[end];
            if (val == 0) continue;
            int dup = 0;
            for (idx_t k = 0; k < part_cnt; ++k)
                if (parts[k] == val) { dup = 1; break; }
            if (!dup) parts[part_cnt++] = val;
        }
    }

    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));
    if (!dp) return 0;
    dp[0] = 1;
    for (idx_t i = 0; i < part_cnt; ++i) {
        idx_t p = parts[i];
        for (idx_t s = p; s <= n; ++s)
            dp[s] += dp[s - p];
    }

    seq_t result = dp[n];
    mem_free(dp);
    return result;
}

seq_t a(idx_t n) {
    seq_t sum = 0;
    for (idx_t k = 0; k <= n; ++k)
        sum += A119999_a(k);
    return sum;
}
