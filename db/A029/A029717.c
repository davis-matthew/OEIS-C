/*
 * A029717  First differences of Kempner numbers A002034.
 * https://oeis.org/A029717
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A002034(n+1) - A002034(n), where A002034(n) is the
 *            smallest m such that n divides m! (Kempner numbers)
 * Range:     i8 n <= 66, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002034_v_p(seq_t m, seq_t p) {
    seq_t result = 0;
    seq_t power = p;
    while (power <= m) {
        result += m / power;
        if (power > m / p) break;
        power *= p;
    }
    return result;
}

static seq_t A002034_min_m(seq_t p, seq_t k, seq_t upper_bound) {
    seq_t lo = 0, hi = upper_bound;
    while (lo < hi) {
        seq_t mid = lo + (hi - lo) / 2;
        if (A002034_v_p(mid, p) >= k) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    return lo;
}

static seq_t A002034_a(seq_t n) {
    if (n == 1) return 1;
    seq_t result = 0;
    seq_t temp = n;
    for (seq_t p = 2; p <= temp / p; p++) {
        if (temp % p == 0) {
            seq_t k = 0;
            while (temp % p == 0) {
                k++;
                temp /= p;
            }
            seq_t m = A002034_min_m(p, k, n);
            if (m > result) result = m;
        }
    }
    if (temp > 1) {
        if (temp > result) result = temp;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t x = (seq_t)n;
    return A002034_a(x + 1) - A002034_a(x);
}
