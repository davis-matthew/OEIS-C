/*
 * A030330  (# 1's)-(# 0's) in first n terms of A030324.
 * https://oeis.org/A030330
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (#1's) - (#0's) among the first n terms of A030324, where
 *            A030324 lists the binary digits of F(2), F(3), F(4), ... row by
 *            row; computed by walking the rows with a bignum Fibonacci
 * Range:     u8 n <= 85, u16 n <= 85, u32 n <= 85, u64 n <= 85, u128 n <= 85,
 *            big any n
 * Validated: partial, pass, 85 terms through n = 85 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

#define A030330_MAXW 256

typedef struct {
    uint32_t w[A030330_MAXW];
    size_t len;
} A030330_Big;

static void A030330_add(const A030330_Big *a, const A030330_Big *c, A030330_Big *b)
{
    size_t i, m = a->len > c->len ? a->len : c->len;
    uint64_t carry = 0;
    for (i = 0; i < m; ++i) {
        uint64_t av = (i < a->len) ? a->w[i] : 0;
        uint64_t cv = (i < c->len) ? c->w[i] : 0;
        uint64_t s = av + cv + carry;
        b->w[i] = (uint32_t)s;
        carry = s >> 32;
    }
    if (carry) {
        b->w[i] = (uint32_t)carry;
        ++i;
    }
    b->len = i;
}

static size_t A030330_bitlen(const A030330_Big *b)
{
    if (b->len == 0) return 0;
    uint32_t msw = b->w[b->len - 1];
    size_t bits = 0;
    while (msw) { ++bits; msw >>= 1; }
    return (b->len - 1) * 32 + bits;
}

static int A030330_bit(const A030330_Big *b, size_t pos)
{
    return (int)((b->w[pos >> 5] >> (pos & 31)) & 1u);
}

seq_t a(idx_t n)
{
    static A030330_Big prev, cur, next;
    long long diff = 0;
    uint64_t remaining = (uint64_t)n;
    prev.w[0] = 1; prev.len = 1;
    cur.w[0] = 1; cur.len = 1;

    for (;;) {
        size_t len = A030330_bitlen(&cur);
        size_t take = (remaining < (uint64_t)len) ? (size_t)remaining : len;
        size_t j;
        for (j = 0; j < take; ++j) {
            int bit = A030330_bit(&cur, len - 1 - j);
            diff += bit ? 1 : -1;
        }
        remaining -= take;
        if (remaining == 0) break;
        A030330_add(&prev, &cur, &next);
        prev = cur;
        cur = next;
    }
    return (seq_t)diff;
}
