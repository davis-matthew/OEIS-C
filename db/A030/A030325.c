/*
 * A030325  Position of n-th 0 in A030324.
 * https://oeis.org/A030325
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A030324, the concatenated
 *            binary digits of F(2), F(3), F(4), ... (F(k) = Fibonacci
 *            numbers); computed by direct scan
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A030325_W 512

typedef struct {
    uint32_t w[A030325_W];
    size_t len;
} A030325_Big;

static void A030325_add(const A030325_Big *a, const A030325_Big *c, A030325_Big *b)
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
    if (carry) { b->w[i] = (uint32_t)carry; ++i; }
    b->len = i;
}

static size_t A030325_bitlen(const A030325_Big *b)
{
    if (b->len == 0) return 0;
    uint32_t msw = b->w[b->len - 1];
    return (b->len - 1) * 32 + (32 - (size_t)__builtin_clz(msw));
}

static size_t A030325_pop(const A030325_Big *b)
{
    size_t i, c = 0;
    for (i = 0; i < b->len; ++i) c += (size_t)__builtin_popcount(b->w[i]);
    return c;
}

static void A030325_copy(A030325_Big *d, const A030325_Big *s)
{
    size_t i;
    for (i = 0; i < s->len; ++i) d->w[i] = s->w[i];
    d->len = s->len;
}

seq_t a(idx_t n)
{
    static A030325_Big prev, cur, nxt;
    uint64_t rem = (uint64_t)n;
    uint64_t pos = 0;
    prev.w[0] = 1; prev.len = 1;
    cur.w[0] = 1; cur.len = 1;

    for (;;) {
        size_t len = A030325_bitlen(&cur);
        size_t zeros = len - A030325_pop(&cur);
        if (rem <= (uint64_t)zeros) {
            size_t j;
            for (j = 0; j < len; ++j) {
                size_t abs_pos = len - 1 - j;
                uint32_t bit = (cur.w[abs_pos >> 5] >> (abs_pos & 31)) & 1u;
                if (!bit) {
                    if (--rem == 0) return (seq_t)(pos + j + 1);
                }
            }
        }
        rem -= (uint64_t)zeros;
        pos += (uint64_t)len;
        A030325_add(&prev, &cur, &nxt);
        A030325_copy(&prev, &cur);
        A030325_copy(&cur, &nxt);
    }
}
