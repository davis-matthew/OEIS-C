/*
 * A167832  A167831(n) + n.
 * https://oeis.org/A167832
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, nonn, look
 * Formula:   a(n) = A167831(n) + n, where A167831(n) is the largest m <= n
 *            with no carry in decimal when adding m to n (digit-wise greedy)
 * Range:     u8 n <= 129, u16 n <= 9999, u32 n <= 9999, u64 n <= 9999,
 *            u128 n <= 9999, big any n
 * Validated: full, pass, 10000 terms through n = 9999 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>

static seq_t A167831_a(idx_t n) {
    if (n == (idx_t)0) {
        return (seq_t)0;
    }
    unsigned char digits[24];
    size_t len = 0;
    idx_t tmp = n;
    while (tmp > 0) {
        digits[len++] = (unsigned char)(tmp % 10);
        tmp /= 10;
    }
    seq_t m = (seq_t)0;
    bool equal = true;
    for (size_t idx = len; idx > 0; --idx) {
        unsigned int n_digit = (unsigned int)digits[idx - 1];
        unsigned int max_digit = 9u - n_digit;
        unsigned int m_digit;
        if (equal) {
            if (n_digit <= max_digit) {
                m_digit = n_digit;
            } else {
                m_digit = max_digit;
                equal = false;
            }
        } else {
            m_digit = max_digit;
        }
        m = m * (seq_t)10 + (seq_t)m_digit;
    }
    return m;
}

seq_t a(idx_t n) {
    return A167831_a(n) + (seq_t)n;
}
