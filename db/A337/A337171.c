/*
 * A337171  a(n) = A004186(n) mod n.
 * https://oeis.org/A337171
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A004186(n) mod n, where A004186(n) is the digits of n
 *            sorted in decreasing order; computed by Horner's rule modulo n
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    int cnt[10] = {0};
    idx_t t = n;
    while (t > 0) {
        cnt[(int)(t % 10)]++;
        t /= 10;
    }
    seq_t N = (seq_t)n;
    seq_t r = 0;
    for (int d = 9; d >= 0; d--) {
        for (int k = 0; k < cnt[d]; k++) {
            r = (r * 10 + (seq_t)d) % N;
        }
    }
    return r;
}
