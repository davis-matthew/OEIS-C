/*
 * A128423  A007376(8n+6).
 * https://oeis.org/A128423
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A007376(8n+6), where A007376(k) is the k-th digit (offset
 *            0) of the concatenation 0,1,2,3,
 * Range:     u8 n <= 104, u16 n <= 104, u32 n <= 104, u64 n <= 104,
 *            u128 n <= 104, big any n
 * Validated: partial, pass, 105 terms through n = 104 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A007376_a(idx_t n) {
    if (n < 10) {
        return (seq_t)n;
    }
    idx_t pos = 10;
    idx_t digits = 2;
    idx_t start = 10;
    while (1) {
        idx_t count = 9;
        for (idx_t i = 1; i < digits; i++) {
            count *= 10;
        }
        idx_t total_digits = count * digits;
        if (total_digits > n - pos || pos + total_digits > n) {
            idx_t offset = n - pos;
            idx_t number_index = offset / digits;
            idx_t digit_index = offset % digits;
            idx_t k = start + number_index;
            idx_t divisor = 1;
            for (idx_t i = 0; i < digits - digit_index - 1; i++) {
                divisor *= 10;
            }
            return (seq_t)((k / divisor) % 10);
        }
        pos += total_digits;
        digits++;
        start *= 10;
    }
}

seq_t a(idx_t n) {
    return A007376_a(8 * n + 6);
}
