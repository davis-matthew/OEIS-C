/*
 * A260341  A002107 with the zero terms omitted.
 * https://oeis.org/A260341
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = n-th nonzero term (0-indexed) of A002107 = Product_{k>=1}
 *            (1 - x^k)^2, with A002107(m) = Sum_{k=0..m}
 *            A010815(k)*A010815(m-k) (pentagonal number theorem); zero terms
 *            skipped by scanning m upward
 * Range:     i8 n <= 48, i16 n <= 48, i32 n <= 48, i64 n <= 48, i128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

static int A002107_eta(uint64_t m) {
    uint64_t t = 24 * m + 1;
    uint64_t s = isqrt_u64(t);
    if (s * s != t) return 0;
    uint64_t j = (s % 6 == 5) ? (s + 1) / 6 : (s - 1) / 6;
    return (j & 1) ? -1 : 1;
}

static seq_t A002107_a(idx_t n) {
    seq_t sum = 0;
    for (uint64_t j = 0;; j++) {
        uint64_t g1 = (j == 0) ? 0 : j * (3 * j - 1) / 2;
        if (g1 > n) break;
        int sg = (j & 1) ? -1 : 1;
        int e = A002107_eta(n - g1);
        if (e) sum += (seq_t)(sg * e);
        if (j > 0) {
            uint64_t g2 = j * (3 * j + 1) / 2;
            if (g2 <= n) {
                e = A002107_eta(n - g2);
                if (e) sum += (seq_t)(sg * e);
            }
        }
    }
    return sum;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    for (idx_t m = 0;; m++) {
        seq_t v = A002107_a(m);
        if (v != 0) {
            if (count == n) return v;
            count++;
        }
    }
}
