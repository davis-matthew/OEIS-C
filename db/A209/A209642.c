/*
 * A209642  A014486-codes for rooted plane trees where non-leaf branching can
 *          occur only at the leftmost branch of any level, but nowhere else.
 *          Reflected from the corresponding rightward branching codes in
 *          A071162, thus not in ascending order.
 * https://oeis.org/A209642
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A056539(A071162(n)) (A071162: rewrite binary of n via
 *            0->01, 1X->1(X')0; A056539: reverse bits, complement if run
 *            count even)
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 32767, u64 n <= 32767,
 *            u128 n <= 32767, big any n
 * Validated: full, pass, 32768 terms through n = 32767 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A071162_enc(idx_t v, idx_t len)
{
    if (len == 0) return (seq_t)0;
    idx_t msb = (v >> (len - 1)) & 1U;
    idx_t sublen = len - 1;
    idx_t mask = (sublen == 0) ? 0 : ((((idx_t)1) << sublen) - 1);
    seq_t rest = A071162_enc(v & mask, sublen);
    if (msb == 0) {
        return ((seq_t)1 << (2 * sublen)) | rest;
    } else {
        return ((seq_t)1 << (2 * len - 1)) | (rest << 1);
    }
}

static seq_t A071162_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t len = 0;
    for (idx_t t = n; t; t >>= 1) len++;
    return A071162_enc(n, len);
}

static seq_t A056539_a(seq_t x)
{
    if (x == 0) return (seq_t)0;
    /* count runs of equal bits */
    seq_t t = x;
    int runs = 1;
    int prev = (int)(t & 1);
    t >>= 1;
    while (t > 0) {
        int b = (int)(t & 1);
        if (b != prev) { runs++; prev = b; }
        t >>= 1;
    }
    int comp = (runs % 2 == 0) ? 1 : 0;
    seq_t r = 0;
    t = x;
    while (t > 0) {
        int b = (int)(t & 1);
        r = (r << 1) | (seq_t)(b ^ comp);
        t >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    return A056539_a(A071162_a(n));
}
