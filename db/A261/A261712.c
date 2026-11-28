/*
 * A261712  Reversed rows of A261644, seen as table read by rows.
 * https://oeis.org/A261712
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   rows of A261644 are the terms with the same binary length of
 *            A260273 (2^L - v, v of bit length L); a(n) = n-th entry of these
 *            rows concatenated, each row reversed. Computed by direct
 *            iteration
 * Range:     u8 n <= 60, u16 n <= 9072, u32 n <= 34467, u64 n <= 34255,
 *            u128 n <= 32220, big n <= 7297
 * Validated: full, timeout, 7297 terms through n = 7297 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <string.h>
#include <stddef.h>

static unsigned A261712_bitlen(seq_t v)
{
    unsigned len = 0;
    seq_t tmp = v;
    while (tmp != (seq_t)0) {
        ++len;
        tmp >>= 1;
    }
    return len;
}

static void A261712_bits(seq_t v, char *buf, size_t bufsize)
{
    unsigned len = A261712_bitlen(v);
    if (len == 0) {
        buf[0] = '0';
        buf[1] = '\0';
        return;
    }
    if (len >= bufsize) len = (unsigned)(bufsize - 1);
    unsigned i;
    for (i = 0; i < len; ++i)
        buf[len - 1 - i] = ((v >> i) & (seq_t)1) ? '1' : '0';
    buf[len] = '\0';
}

static seq_t A261712_missing(seq_t x)
{
    static char bitsx[8192];
    static char bitsp[512];

    A261712_bits(x, bitsx, sizeof(bitsx));

    seq_t k = (seq_t)1;
    while (true) {
        A261712_bits(k, bitsp, sizeof(bitsp));
        if (strstr(bitsx, bitsp) == NULL)
            return k;
        ++k;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    seq_t v = (seq_t)1;
    idx_t s0 = 0;
    idx_t len = 0;
    unsigned L = 1;

    while (true) {
        L = A261712_bitlen(v);
        len = 0;
        seq_t w = v;
        while (A261712_bitlen(w) == L) {
            ++len;
            w = w + A261712_missing(w);
        }
        if (n <= s0 + len)
            break;
        s0 += len;
        v = w;
    }

    idx_t j = n - s0;          /* 1-based position in reversed row */
    idx_t t = len - j;         /* 0-based index in forward row */
    seq_t w = v;
    idx_t i;
    for (i = 0; i < t; ++i)
        w = w + A261712_missing(w);

    seq_t p = (seq_t)1;
    unsigned b;
    for (b = 0; b < L; ++b)
        p <<= 1;
    return (seq_t)(p - w);
}
