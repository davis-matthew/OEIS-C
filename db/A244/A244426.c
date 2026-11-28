/*
 * A244426  Take the sequence of almost-natural numbers (A007376) and reverse
 *          successive subsequences of lengths 1,2,3,4,...
 * https://oeis.org/A244426
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, tabl
 * Formula:   a(n) = A007376(T(k) - i + 1) where T(k)=k(k+1)/2, k = least with
 *            T(k) >= n, i = n - T(k-1); i.e. blocks of length k of A007376
 *            (from index 1) are reversed
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static seq_t A244426_A007376_a(idx_t n) {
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
        if (pos + total_digits > n) {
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
    idx_t k = (idx_t)sqrt(2.0 * (double)n);
    if (k < 1) k = 1;
    while (k > 1 && (k - 1) * k / 2 >= n) k--;
    while (k * (k + 1) / 2 < n) k++;
    idx_t prev = k * (k - 1) / 2;
    idx_t i = n - prev;
    idx_t src = prev + (k + 1 - i);
    return A244426_A007376_a(src);
}
