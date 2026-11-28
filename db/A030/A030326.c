/*
 * A030326  Position of n-th 1 in A030324.
 * https://oeis.org/A030326
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A030324, the concatenated
 *            binary expansions of F(2), F(3), F(4), ...; computed by scanning
 *            rows
 * Range:     u8 n <= 62, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

#define A030326_W 16

typedef struct {
    uint32_t w[A030326_W];
} A030326_Big;

static void A030326_add(const A030326_Big *x, const A030326_Big *y, A030326_Big *r)
{
    uint64_t carry = 0;
    for (int i = 0; i < A030326_W; ++i) {
        uint64_t s = (uint64_t)x->w[i] + y->w[i] + carry;
        r->w[i] = (uint32_t)s;
        carry = s >> 32;
    }
}

seq_t a(idx_t n)
{
    idx_t remaining = n;
    idx_t offset = 0;
    A030326_Big prev, cur, next;
    for (int i = 0; i < A030326_W; ++i) { prev.w[i] = 0; cur.w[i] = 0; }
    prev.w[0] = 1;
    cur.w[0] = 1;

    for (;;) {
        int top = A030326_W - 1;
        while (top > 0 && cur.w[top] == 0) --top;
        int len = top * 32;
        {
            uint32_t m = cur.w[top];
            int b = 0;
            while (m) { ++b; m >>= 1; }
            len += b;
        }
        idx_t pc = 0;
        for (int i = 0; i <= top; ++i) {
            uint32_t m = cur.w[i];
            while (m) { pc += (m & 1u); m >>= 1; }
        }
        if (remaining <= pc) {
            for (int p = 0; p < len; ++p) {
                int bit = len - 1 - p;
                if ((cur.w[bit >> 5] >> (bit & 31)) & 1u) {
                    if (--remaining == 0)
                        return (seq_t)(offset + (idx_t)p + 1);
                }
            }
        }
        remaining -= pc;
        offset += (idx_t)len;
        A030326_add(&prev, &cur, &next);
        prev = cur;
        cur = next;
    }
}
