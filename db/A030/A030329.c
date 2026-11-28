/*
 * A030329  Length of n-th run of 1's in A030324.
 * https://oeis.org/A030329
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th maximal run of 1's in the
 *            concatenation of binary expansions of Fibonacci(k+1), k>=1
 *            (A030324); computed by scanning the bit stream
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A030329_W 512

typedef struct {
    uint32_t w[A030329_W];
    size_t len;
} A030329_Big;

static void A030329_add(const A030329_Big *a, const A030329_Big *c, A030329_Big *b)
{
    size_t i, m = a->len > c->len ? a->len : c->len;
    uint64_t carry = 0;
    for (i = 0; i < m; ++i) {
        uint64_t s = (uint64_t)(i < a->len ? a->w[i] : 0)
                   + (uint64_t)(i < c->len ? c->w[i] : 0) + carry;
        b->w[i] = (uint32_t)s;
        carry = s >> 32;
    }
    if (carry) { b->w[i] = (uint32_t)carry; ++i; }
    b->len = i;
}

seq_t a(idx_t n)
{
    static A030329_Big prev, cur, next;
    idx_t runs = 0;
    idx_t run = 0;
    prev.w[0] = 1; prev.len = 1;
    cur.w[0] = 1; cur.len = 1;
    for (;;) {
        uint32_t msw = cur.w[cur.len - 1];
        size_t bits = (cur.len - 1) * 32 + (32 - (size_t)__builtin_clz(msw));
        size_t p;
        for (p = bits; p-- > 0; ) {
            if ((cur.w[p >> 5] >> (p & 31)) & 1u) {
                run++;
            } else if (run > 0) {
                runs++;
                if (runs == n) return (seq_t)run;
                run = 0;
            }
        }
        A030329_add(&prev, &cur, &next);
        prev = cur;
        cur = next;
    }
}
