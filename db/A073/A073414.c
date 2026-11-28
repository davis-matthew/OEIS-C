/*
 * A073414  Numerator of the n-th convergent to Sum_{k>=0} 1/2^(2^k).
 * https://oeis.org/A073414
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, frac, nonn
 * Formula:   a(n) = a(n-1)*A007400(n-1) + a(n-2), a(1) = 0, a(2) = 1
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 18, u64 n <= 34, u128 n <= 66,
 *            big any n
 * Validated: full, pass, 1650 terms through n = 1650 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007400_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (n == 2) return 4;

    idx_t r8 = n % 8;

    if (r8 == 0 || r8 == 3) {
        return 2;
    } else if (r8 == 1) {
        return A007400_a((n + 1) / 2);
    } else if (r8 == 2) {
        return A007400_a((n + 2) / 2);
    } else if (r8 == 4 || r8 == 7) {
        return 4;
    } else if (r8 == 5) {
        return (n % 16 == 5) ? 4 : 6;
    } else {
        return (n % 16 == 6) ? 6 : 4;
    }
}

seq_t a(idx_t n) {
    if (n <= 1) return 0;
    seq_t prev = 0, cur = 1;
    for (idx_t k = 3; k <= n; k++) {
        seq_t next = cur * A007400_a(k - 1) + prev;
        prev = cur;
        cur = next;
    }
    return cur;
}
