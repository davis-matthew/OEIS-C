/*
 * A103397  Semiprimes in A103377.
 * https://oeis.org/A103397
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th distinct value b of A103377 (b(1)=...=b(10)=1,
 *            b(k)=b(k-9)+b(k-10)) that is a semiprime (A001358); computed by
 *            iteration and trial division
 * Range:     u8 n <= 12, u16 n <= 21, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 37 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static bool A103397_semi(seq_t m) {
    if (m < 4) return false;
    for (seq_t d = 2; d <= m / d; d += (d == 2 ? 1 : 2)) {
        if (m % d == 0) {
            seq_t q = m / d;
            for (seq_t e = d; e <= q / e; e += (e == 2 ? 1 : 2)) {
                if (q % e == 0) return false;
            }
            return true;
        }
    }
    return false;
}

seq_t a(idx_t n) {
    seq_t w[10];
    for (int i = 0; i < 10; ++i) w[i] = 1;
    seq_t prev = 1;
    idx_t count = 0;
    for (idx_t j = 11; ; ++j) {
        int k = (int)(j % 10);
        int k1 = (int)((j + 1) % 10);
        seq_t v = w[k1] + w[k];
        if (v < prev) return 0; /* overflow in fixed-width build */
        w[k] = v;
        if (v == prev) continue;
        prev = v;
        if (A103397_semi(v)) {
            ++count;
            if (count == n) return v;
        }
    }
}
