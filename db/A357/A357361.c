/*
 * A357361  Smallest number k such that A345112(k) = n.
 * https://oeis.org/A357361
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, more
 * Formula:   a(n) = least k such that A345112(k) = n; found by direct search
 *            over k, iterating x -> x + rotate_left_digits(x) at most n times
 *            per k
 * Range:     u8 n <= 9, u16 n <= 19, u32 n <= 25, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 25 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

#define A357361_BUF 512

static bool A357361_is_pal(const uint8_t *d, size_t len)
{
    size_t i = 0, j = len - 1;
    while (i < j) {
        if (d[i] != d[j]) return false;
        i++; j--;
    }
    return true;
}

/* returns true if first palindrome is reached at exactly step n */
static bool A357361_check(idx_t k, idx_t n)
{
    uint8_t d[A357361_BUF], r[A357361_BUF];
    size_t len = 0;
    idx_t t = k;
    while (t > 0) { d[len++] = (uint8_t)(t % 10); t /= 10; }
    if (len == 0) { d[0] = 0; len = 1; }
    for (idx_t s = 1; s <= n; s++) {
        if (len + 2 >= A357361_BUF) return false;
        r[0] = d[len - 1];
        for (size_t i = 1; i < len; i++) r[i] = d[i - 1];
        unsigned carry = 0;
        for (size_t i = 0; i < len; i++) {
            unsigned sum = (unsigned)d[i] + (unsigned)r[i] + carry;
            d[i] = (uint8_t)(sum % 10);
            carry = sum / 10;
        }
        if (carry) d[len++] = (uint8_t)carry;
        while (len > 1 && d[len - 1] == 0) len--;
        if (A357361_is_pal(d, len)) return s == n;
    }
    return false;
}

seq_t a(idx_t n)
{
    for (idx_t k = 1; ; k++) {
        if (A357361_check(k, n)) return (seq_t)k;
    }
}
