/*
 * A118172  Duplicate of A071037.
 * https://oeis.org/A118172
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = T(R, n - R^2) where R = floor(sqrt(n)); row r (length
 *            2r+1) of Rule 158 cellular automaton started from a single 1,
 *            new cell = (158 >> (4*left+2*mid+right)) & 1
 * Range:     i8 n <= 104, i16 n <= 104, i32 n <= 104, i64 n <= 104,
 *            i128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    /* R = floor(sqrt(n)) by binary search */
    idx_t lo = 0, hi = (idx_t)1 << 32;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if ((__uint128_t)mid * mid <= n) lo = mid; else hi = mid - 1;
    }
    idx_t R = lo;

    size_t maxlen = (size_t)(2 * R + 1);
    uint8_t *prev = (uint8_t *)malloc(maxlen + 2);
    uint8_t *curr = (uint8_t *)malloc(maxlen + 2);
    if (!prev || !curr) {
        free(prev);
        free(curr);
        return (seq_t)0;
    }
    prev[0] = 1;

    for (idx_t r = 1; r <= R; ++r) {
        size_t prev_len = (size_t)((r - 1) * 2 + 1);
        size_t curr_len = (size_t)(r * 2 + 1);
        for (size_t k = 0; k < curr_len; ++k) {
            unsigned left  = (k >= 2) ? prev[k - 2] : 0;
            unsigned mid   = (k >= 1 && k - 1 < prev_len) ? prev[k - 1] : 0;
            unsigned right = (k < prev_len) ? prev[k] : 0;
            unsigned pattern = (left << 2) | (mid << 1) | right;
            curr[k] = (uint8_t)((158u >> pattern) & 1u);
        }
        uint8_t *t = prev; prev = curr; curr = t;
    }

    idx_t offset = n - R * R;
    uint8_t result = prev[(size_t)offset];
    free(prev);
    free(curr);
    return (seq_t)result;
}
