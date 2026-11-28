/*
 * A163095  a(n) = A000788(n)^2.
 * https://oeis.org/A163095
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = A000788(n)^2, where A000788(n) = Sum_{k=0..n}
 *            popcount(k), computed per bit position
 * Range:     u8 n <= 9, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A000788_a(idx_t n) {
    seq_t total = 0;
    idx_t N = n + 1;
    for (int i = 0; i < 64; i++) {
        idx_t half = (idx_t)1 << i;
        if (half > n) break;
        idx_t full, rem;
        if (i == 63) {
            full = 0;
            rem = N;
        } else {
            full = N >> (i + 1);
            rem = N & ((half << 1) - 1);
        }
        idx_t cnt = full * half;
        if (rem > half) cnt += rem - half;
        total += (seq_t)cnt;
    }
    return total;
}

seq_t a(idx_t n) {
    seq_t s = A000788_a(n);
    return s * s;
}
