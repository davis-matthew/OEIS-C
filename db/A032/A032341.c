/*
 * A032341  Duplicate of A023761.
 * https://oeis.org/A032341
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A023761(n+1); the n-th positive integer whose base-5
 *            digits are in nonincreasing order
 * Range:     i8 n <= 43, i16 n <= 43, i32 n <= 43, i64 n <= 43, i128 n <= 43,
 *            big any n
 * Validated: full, pass, 43 terms through n = 43 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline idx_t A023761_nCk(idx_t n, idx_t k)
{
    idx_t res = 1;
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    for (idx_t i = 1; i <= k; ++i) {
        res = res * (n - k + i) / i;
    }
    return res;
}

static seq_t A023761_a(idx_t n)
{
    if (n == 1) return (seq_t)0;

    idx_t L = 1;
    for (;;) {
        idx_t cum = A023761_nCk(L + 5, 5) - L;
        if (cum >= n) break;
        ++L;
    }

    idx_t prev_cum = A023761_nCk(L + 4, 5) - (L - 1);
    idx_t offset   = n - prev_cum - 1;

    seq_t val = 0;
    int max_digit = 4;

    for (int pos = 0; pos < (int)L; ++pos) {
        idx_t rem = L - pos - 1;
        int start = (pos == 0) ? 1 : 0;

        for (int d = start; d <= max_digit; ++d) {
            idx_t cnt = A023761_nCk(rem + d, d);
            if (offset < cnt) {
                val = val * (seq_t)5 + (seq_t)d;
                max_digit = d;
                break;
            } else {
                offset -= cnt;
            }
        }
    }

    return val;
}

seq_t a(idx_t n)
{
    return A023761_a(n + 1);
}
