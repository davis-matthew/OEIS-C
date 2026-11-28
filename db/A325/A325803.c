/*
 * A325803  Nonzero terms of Product_{k=0..floor(log_2(n))} (1 +
 *          A004718(floor(n/(2^k)))).
 * https://oeis.org/A325803
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   a(n) = A329893(m) where m is the n-th index (m = 0, 1, 2, ...)
 *            with A329893(m) != 0, and A329893(m) =
 *            Product_{k=0..floor(log_2(m))} (1 + A004718(floor(m/2^k))).
 *            Found by scanning m upward
 * Range:     i8 n <= 10, i16 n <= 43, i32 n <= 976, i64 n <= 13496,
 *            i128 n <= 13496, big any n
 * Validated: full, pass, 13496 terms through n = 13496 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int nz_A329893(idx_t m) {
    int msb = -1;
    idx_t t = m;
    while (t > 0) { msb++; t >>= 1; }
    long long v = 0;
    for (int i = msb; i >= 0; i--) {
        if ((m >> i) & 1) v += 1; else v = -v;
        if (v == -1) return 0;
    }
    return 1;
}

static seq_t val_A329893(idx_t m) {
    int msb = -1;
    idx_t t = m;
    while (t > 0) { msb++; t >>= 1; }
    seq_t prod = 1;
    long long v = 0;
    for (int i = msb; i >= 0; i--) {
        if ((m >> i) & 1) v += 1; else v = -v;
        prod *= (seq_t)(v + 1);
    }
    return prod;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    idx_t m = 0;
    for (;; m++) {
        if (nz_A329893(m)) {
            count++;
            if (count == n) return val_A329893(m);
        }
    }
}
