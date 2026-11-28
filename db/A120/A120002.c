/*
 * A120002  First differences of A119999.
 * https://oeis.org/A120002
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A119999(n+1) - A119999(n), where A119999(n) counts
 *            partitions of n into parts that are decimal substrings of n
 *            (coin-change DP)
 * Range:     i8 n <= 96, i16 n <= 96, i32 n <= 96, i64 n <= 96, i128 n <= 96,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 96 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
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
    return A119999_a(n + 1) - A119999_a(n);
}
