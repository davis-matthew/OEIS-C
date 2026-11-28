/*
 * A030328  Length of n-th run of 0's in A030324.
 * https://oeis.org/A030328
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of 0's in the concatenated
 *            binary expansions of Fibonacci(k+1), k>=1 (A030324); each row
 *            starts with 1, so runs never span rows. Computed by scanning
 *            bigint Fibonacci numbers
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

#define A030328_MAX_WORDS 256

typedef struct {
    uint32_t w[A030328_MAX_WORDS];
    size_t len;
} A030328_Big;

static void A030328_set1(A030328_Big *b) { b->w[0] = 1; b->len = 1; }

static void A030328_add(const A030328_Big *a, const A030328_Big *c, A030328_Big *b)
{
    size_t i, maxlen = a->len > c->len ? a->len : c->len;
    uint64_t carry = 0;
    for (i = 0; i < maxlen; ++i) {
        uint64_t av = (i < a->len) ? a->w[i] : 0;
        uint64_t cv = (i < c->len) ? c->w[i] : 0;
        uint64_t sum = av + cv + carry;
        b->w[i] = (uint32_t)sum;
        carry = sum >> 32;
    }
    if (carry) {
        b->w[i] = (uint32_t)carry;
        ++i;
    }
    b->len = i;
}

static size_t A030328_bitlen(const A030328_Big *b)
{
    if (b->len == 0) return 0;
    uint32_t msw = b->w[b->len - 1];
    size_t bits = 0;
    while (msw) { ++bits; msw >>= 1; }
    return (b->len - 1) * 32 + bits;
}

seq_t a(idx_t n)
{
    idx_t remaining = n;
    static A030328_Big prev, cur, next;
    A030328_set1(&prev);
    A030328_set1(&cur);

    for (;;) {
        size_t len = A030328_bitlen(&cur);
        size_t cnt = 0;
        size_t i;
        for (i = len; i-- > 0;) {
            int bit = (cur.w[i >> 5] >> (i & 31)) & 1;
            if (bit) {
                if (cnt > 0) {
                    if (remaining == 1) return (seq_t)cnt;
                    --remaining;
                    cnt = 0;
                }
            } else {
                ++cnt;
            }
        }
        if (cnt > 0) {
            if (remaining == 1) return (seq_t)cnt;
            --remaining;
        }
        A030328_add(&prev, &cur, &next);
        prev = cur;
        cur = next;
    }
}
