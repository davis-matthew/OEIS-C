/*
 * A318306  Additive with a(p^e) = A002487(e).
 * https://oeis.org/A318306
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{p^e || n} A002487(e), additive; A002487(0)=0,
 *            A002487(1)=1, A002487(2k)=A002487(k),
 *            A002487(2k+1)=A002487(k)+A002487(k+1)
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A002487_a(idx_t n) {
    if (n == 0) return 0;
    if (n == 1) return 1;
    if (n % 2 == 0) {
        return A002487_a(n / 2);
    } else {
        return A002487_a(n / 2) + A002487_a(n / 2 + 1);
    }
}

seq_t a(idx_t n) {
    seq_t total = 0;
    idx_t p;
    if (n < 2) return 0;
    for (p = 2; p <= n / p; p++) {
        if (n % p == 0) {
            idx_t e = 0;
            while (n % p == 0) {
                n /= p;
                e++;
            }
            total += A002487_a(e);
            if (p == 2) p = 2; /* continue normally */
        }
    }
    if (n > 1) total += 1;
    return total;
}
