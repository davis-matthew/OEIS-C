/*
 * A295079  a(n) = least k > n such that A002487(k) = A002487(n).
 * https://oeis.org/A295079
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > n such that A002487(k) = A002487(n); found by a
 *            linear search over k in (n, 2n], with A002487 computed from the
 *            binary digits of k
 * Range:     u8 n <= 127, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A295079_stern(idx_t n) {
    seq_t x = 1, y = 0;
    while (n > 0) {
        if (n & 1) y += x;
        else x += y;
        n >>= 1;
    }
    return y;
}

seq_t a(idx_t n) {
    seq_t target = A295079_stern(n);
    idx_t k = n + 1;
    while (A295079_stern(k) != target) k++;
    return (seq_t)k;
}
