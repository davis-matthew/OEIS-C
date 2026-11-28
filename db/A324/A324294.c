/*
 * A324294  a(n) = A002487(1+sigma(n)).
 * https://oeis.org/A324294
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A002487(1+sigma(n)), where A002487 is Stern's diatomic
 *            series: A002487(0) = 0, A002487(1) = 1, A002487(2k) =
 *            A002487(k), A002487(2k+1) = A002487(k) + A002487(k+1)
 * Range:     u8 n <= 107, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   sigma
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/sigma.h"

static seq_t A002487_a(seq_t m) {
    seq_t x = 1, y = 0;
    while (m > 0) {
        if ((m & 1) == 1) {
            y += x;
        } else {
            x += y;
        }
        m >>= 1;
    }
    return y;
}

seq_t a(idx_t n) {
    seq_t s = sigma(n);
    return A002487_a(s + 1);
}
