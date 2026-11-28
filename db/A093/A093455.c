/*
 * A093455  a(n) = floor(A093456(n+1)/A093456(n)).
 * https://oeis.org/A093455
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, less
 * Formula:   a(n) = floor(A093456(n+1)/A093456(n)), where A093456(n) is the
 *            product of the composite numbers in [n*(n-1)/2 + 1, n*(n+1)/2];
 *            both products are built exactly as multi-limb integers and
 *            divided by shift-subtract long division
 * Range:     u8 n <= 5, u16 n <= 14, u32 n <= 40, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A093455_is_composite(uint64_t v)
{
    if (v < 4) return false;
    if (v % 2 == 0) return true;
    for (uint64_t d = 3; d * d <= v; d += 2)
        if (v % d == 0) return true;
    return false;
}

typedef struct {
    uint32_t *d;
    size_t len;
    size_t cap;
} A093455_big;

static void A093455_big_init(A093455_big *b)
{
    b->cap = 8;
    b->d = (uint32_t *)malloc(b->cap * sizeof(uint32_t));
    b->d[0] = 1;
    b->len = 1;
}

static void A093455_big_mul_small(A093455_big *b, uint64_t v)
{
    /* v < 2^32 assumed */
    uint64_t carry = 0;
    for (size_t i = 0; i < b->len; ++i) {
        uint64_t t = (uint64_t)b->d[i] * v + carry;
        b->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    while (carry) {
        if (b->len == b->cap) {
            b->cap *= 2;
            b->d = (uint32_t *)realloc(b->d, b->cap * sizeof(uint32_t));
        }
        b->d[b->len++] = (uint32_t)carry;
        carry >>= 32;
    }
}

/* Product of composites in [lo, hi] as a big integer. */
static void A093455_product(uint64_t lo, uint64_t hi, A093455_big *b)
{
    A093455_big_init(b);
    for (uint64_t v = lo; v <= hi; ++v)
        if (A093455_is_composite(v))
            A093455_big_mul_small(b, v);
    while (b->len > 1 && b->d[b->len - 1] == 0) b->len--;
}

seq_t a(idx_t n)
{
    uint64_t un = (uint64_t)n;
    uint64_t t0 = un * (un - 1) / 2;      /* T(n-1) */
    uint64_t t1 = un * (un + 1) / 2;      /* T(n)   */
    uint64_t t2 = (un + 1) * (un + 2) / 2;/* T(n+1) */

    A093455_big N, D;
    A093455_product(t1 + 1, t2, &N);
    A093455_product(t0 + 1, t1, &D);

    size_t L = D.len + 1;
    uint32_t *r = (uint32_t *)calloc(L, sizeof(uint32_t));
    seq_t q = (seq_t)0;

    for (size_t li = N.len; li-- > 0;) {
        for (int bit = 31; bit >= 0; --bit) {
            uint32_t inbit = (N.d[li] >> bit) & 1u;
            /* r = r*2 + inbit */
            for (size_t i = L - 1; i > 0; --i)
                r[i] = (r[i] << 1) | (r[i - 1] >> 31);
            r[0] = (r[0] << 1) | inbit;
            /* compare r with D */
            int cmp = 0;
            for (size_t i = L; i-- > 0;) {
                uint32_t dv = (i < D.len) ? D.d[i] : 0u;
                if (r[i] != dv) { cmp = (r[i] > dv) ? 1 : -1; break; }
            }
            if (cmp >= 0) {
                uint64_t borrow = 0;
                for (size_t i = 0; i < L; ++i) {
                    uint64_t dv = (i < D.len) ? (uint64_t)D.d[i] : 0u;
                    uint64_t sub = dv + borrow;
                    uint64_t cur = (uint64_t)r[i];
                    if (cur >= sub) { r[i] = (uint32_t)(cur - sub); borrow = 0; }
                    else { r[i] = (uint32_t)(cur + ((uint64_t)1 << 32) - sub); borrow = 1; }
                }
                q = q * 2 + 1;
            } else {
                q = q * 2;
            }
        }
    }

    free(r);
    free(N.d);
    free(D.d);
    return q;
}
