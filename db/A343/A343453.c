/*
 * A343453  The number of 3's minus the number of 2's among the first n terms
 *          of A342101.
 * https://oeis.org/A343453
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = #{k<=n : A342101(k)=3} - #{k<=n : A342101(k)=2}; computed
 *            by direct counting over the first n terms of A342101
 * Range:     i8 n <= 87, i16 n <= 87, i32 n <= 87, i64 n <= 87, i128 n <= 87,
 *            big any n
 * Validated: partial, pass, 87 terms through n = 87 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A342101_a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (n <= 3) return (seq_t)(n);
    idx_t len = 3;
    while (len < n) {
        len = (len << 1) - 1;
    }
    while (n > 3) {
        idx_t lenprev = (len + 1) >> 1;
        idx_t midprev = lenprev >> 1;
        if (n <= lenprev) {
            len = lenprev;
            continue;
        }
        n -= lenprev;
        if (n <= midprev) {
        } else {
            n += 1;
        }
        len = lenprev;
    }
    return (seq_t)(n);
}

seq_t a(idx_t n) {
    long long diff = 0;
    for (idx_t i = 1; i <= n; i++) {
        long long v = (long long)A342101_a(i);
        if (v == 3) diff++;
        else if (v == 2) diff--;
    }
    return (seq_t)diff;
}
