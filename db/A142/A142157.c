/*
 * A142157  Last digit of A003319(n).
 * https://oeis.org/A142157
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, less
 * Formula:   a(n) = A003319(n) mod 10, with A003319(n) = n! - Sum_{k=1..n-1}
 *            k!*A003319(n-k), A003319(0) = 1 (k! = 0 mod 10 for k >= 5)
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 101 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    static const int f[5] = {1, 1, 2, 6, 4}; /* k! mod 10, k = 0..4 */
    int h[5];
    h[0] = 1;
    if (n == 0) return (seq_t)1;
    for (idx_t i = 1; i <= n; i++) {
        int r = (i < 5) ? f[i] : 0;
        for (idx_t k = 1; k <= 4 && k < i; k++) {
            r -= f[k] * h[(i - k) % 5];
        }
        r %= 10;
        if (r < 0) r += 10;
        h[i % 5] = r;
    }
    return (seq_t)h[n % 5];
}
