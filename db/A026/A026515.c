/*
 * A026515  a(n) = length of n-th run of identical symbols in A026513.
 * https://oeis.org/A026515
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of n-th run of equal terms in A026513, where
 *            A026513(m) = 1 + t(3m+2), t = Thue-Morse (A010060); computed by
 *            scanning the sequence directly
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A026515_par(uint64_t k) {
    int p = 0;
    while (k) {
        p ^= (int)(k & 1);
        k >>= 1;
    }
    return p;
}

seq_t a(idx_t n) {
    uint64_t m = 0;
    int cur = A026515_par(2);
    uint64_t count = 0;
    uint64_t len = 1;
    for (;;) {
        m++;
        int p = A026515_par(3 * m + 2);
        if (p == cur) {
            len++;
        } else {
            count++;
            if (count == (uint64_t)n) return (seq_t)len;
            cur = p;
            len = 1;
        }
    }
}
