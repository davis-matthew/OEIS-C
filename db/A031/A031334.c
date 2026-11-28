/*
 * A031334  Position of n-th 9 in A031324.
 * https://oeis.org/A031334
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = 0-based position of the n-th digit 9 in the
 *            concatenated decimal digits of F(1), F(2), F(3), ...
 *            (1,1,2,3,5,8,1,3,2,1,...)
 * Range:     u8 n <= 21, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint8_t *d;   /* little-endian decimal digits */
    size_t len;
} A031334_Big;

static A031334_Big A031334_add(const A031334_Big *x, const A031334_Big *y)
{
    A031334_Big r;
    size_t m = x->len > y->len ? x->len : y->len, i;
    r.d = (uint8_t *)malloc(m + 1);
    if (!r.d) abort();
    unsigned carry = 0;
    for (i = 0; i < m; i++) {
        unsigned s = (i < x->len ? x->d[i] : 0) + (i < y->len ? y->d[i] : 0) + carry;
        r.d[i] = (uint8_t)(s % 10);
        carry = s / 10;
    }
    if (carry) r.d[i++] = (uint8_t)carry;
    r.len = i;
    return r;
}

seq_t a(idx_t n)
{
    static size_t *pos = NULL;
    static size_t npos = 0, cap = 0;
    static size_t total = 0;          /* digits emitted so far (from F(1)) */
    static A031334_Big prev, curr;
    static int init = 0;

    if (!init) {
        prev.d = (uint8_t *)malloc(1);
        curr.d = (uint8_t *)malloc(1);
        if (!prev.d || !curr.d) abort();
        prev.d[0] = 1; prev.len = 1;   /* F(1) */
        curr.d[0] = 1; curr.len = 1;   /* F(2) */
        total = 2;                     /* digits "1","1" at positions 0,1 */
        init = 1;
    }
    while (npos < (size_t)n) {
        A031334_Big nx = A031334_add(&prev, &curr);
        for (size_t i = nx.len; i-- > 0; ) {
            if (nx.d[i] == 9) {
                if (npos == cap) {
                    cap = cap ? cap * 2 : 256;
                    size_t *t = (size_t *)realloc(pos, cap * sizeof(size_t));
                    if (!t) abort();
                    pos = t;
                }
                pos[npos++] = total;   /* 0-based position */
            }
            total++;
        }
        free(prev.d);
        prev = curr;
        curr = nx;
    }
    return (seq_t)pos[(size_t)n - 1];
}
