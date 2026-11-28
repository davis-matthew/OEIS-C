/*
 * A168542  Number of trees that have a maximum 'n'.
 * https://oeis.org/A168542
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=a(1)=a(2)=1, a(3*2^m + k) = A003095(m+2) * a(n - 2*2^m) for
 *            0 <= k < 3*2^m, where A003095(n) = A003095(n-1)^2 + 1,
 *            A003095(0) = 0
 * Range:     u8 n <= 14, u16 n <= 28, u32 n <= 56, u64 n <= 110,
 *            u128 n <= 220, big any n
 * Validated: full, pass, 5655 terms through n = 5654 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A003095_a(idx_t n) {
    if (n == 0) return 0;
    seq_t result = 0;
    for (idx_t i = 1; i <= n; i++) {
        result = result * result + 1;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t res = 1;
    while (n >= 3) {
        idx_t p = 1;
        idx_t m = 0;
        while (p <= n / 6) { /* largest p=2^m with 3*p <= n */
            p *= 2;
            m++;
        }
        res = res * A003095_a(m + 2);
        n -= 2 * p;
    }
    return res;
}
