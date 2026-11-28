/*
 * A024596  a(n) = s(1)t(n) + s(2)t(n-1) + ... + s(k)t(n+1-k), where k = [
 *          (n+1)/2 ], s = (F(2), F(3), ...), t = A014306.
 * https://oeis.org/A024596
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=1..k} F(i+1)*t(n+1-i), k = floor((n+1)/2), t =
 *            A014306 (t(m)=0 if m is tetrahedral m(m+1)(m+2)/6, else 1)
 * Range:     u8 n <= 20, u16 n <= 42, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A024596_t(idx_t m) {
    idx_t j;
    for (j = 0;; j++) {
        idx_t v = j * (j + 1) * (j + 2) / 6;
        if (v == m) return 0;
        if (v > m) return 1;
    }
}

seq_t a(idx_t n) {
    idx_t k = (n + 1) / 2;
    seq_t fp = 1, fc = 1; /* F(1), F(2) */
    seq_t sum = 0;
    idx_t i;
    for (i = 1; i <= k; i++) {
        if (A024596_t(n + 1 - i)) sum += fc;
        seq_t nx = fp + fc;
        fp = fc;
        fc = nx;
    }
    return sum;
}
