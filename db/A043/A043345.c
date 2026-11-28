/*
 * A043345  Duplicate of A023718.
 * https://oeis.org/A043345
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th positive integer with exactly one digit 3 in base 4
 *            (A023718); computed by combinatorial unranking of base-4 digits
 * Range:     i8 n <= 21, i16 n <= 21, i32 n <= 21, i64 n <= 21, i128 n <= 21,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 21 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A043345_mulsat(idx_t a, idx_t b) {
    if (a == 0 || b == 0) return 0;
    if (a > (idx_t)(~(idx_t)0) / b) return ~(idx_t)0;
    return a * b;
}

/* number of base-4 digit strings of length r over {0,1,2,3} with exactly k threes (k = 0 or 1), saturating */
static idx_t A043345_cnt(idx_t r, int k) {
    if (k == 0) {
        idx_t p = 1;
        for (idx_t i = 0; i < r; i++) p = A043345_mulsat(p, 3);
        return p;
    }
    if (r == 0) return 0;
    idx_t p = 1;
    for (idx_t i = 0; i + 1 < r; i++) p = A043345_mulsat(p, 3);
    return A043345_mulsat(p, r);
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    idx_t rem = n;
    idx_t L = 1;
    for (;; L++) {
        idx_t c0 = A043345_cnt(L - 1, 0);
        idx_t c1 = A043345_cnt(L - 1, 1);
        idx_t total = c0;
        idx_t t1 = A043345_mulsat(c1, 2);
        if (total > ~(idx_t)0 - t1) total = ~(idx_t)0; else total += t1;
        if (rem <= total) break;
        rem -= total;
    }
    seq_t val = 0;
    int k = 1;
    for (idx_t pos = 0; pos < L; pos++) {
        idx_t r = L - 1 - pos;
        int d = (pos == 0) ? 1 : 0;
        for (; d <= 3; d++) {
            idx_t c;
            if (d == 3) {
                if (k != 1) continue;
                c = A043345_cnt(r, 0);
            } else {
                c = A043345_cnt(r, k);
            }
            if (rem <= c) break;
            rem -= c;
        }
        if (d == 3) k = 0;
        val = val * 4 + d;
    }
    return val;
}
