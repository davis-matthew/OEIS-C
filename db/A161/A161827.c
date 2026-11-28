/*
 * A161827  Complement of A006446.
 * https://oeis.org/A161827
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   with s the least integer such that s*(s-1) >= n and r = n -
 *            (s-1)*(s-2): a(n) = s^2 + r if r <= s-1, else s^2 + r + 1
 * Range:     u8 n <= 72, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/isqrt.h"

seq_t a(idx_t n) {
    seq_t m = (seq_t)n;
    seq_t s = (seq_t)isqrt(n) + 1;
    while (s * (s - 1) < m) s++;
    while (s > 2 && (s - 1) * (s - 2) >= m) s--;
    seq_t r = m - (s - 1) * (s - 2);
    if (r <= s - 1) return s * s + r;
    return s * s + r + 1;
}
