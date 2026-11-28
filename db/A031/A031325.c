/*
 * A031325  Position of n-th 0 in A031324.
 * https://oeis.org/A031325
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the concatenation of decimal
 *            digits of Fibonacci numbers 1, 2, 3, 5, 8, 13, ... (F(2), F(3),
 *            ...); computed by generating Fibonacci numbers as decimal digit
 *            arrays and recording zero positions
 * Range:     u8 n <= 18, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

typedef struct {
    uint8_t *d;   /* little-endian decimal digits */
    size_t len;
} A031325_Big;

static A031325_Big A031325_add(const A031325_Big *a, const A031325_Big *b)
{
    A031325_Big r;
    size_t m = a->len > b->len ? a->len : b->len;
    size_t i;
    unsigned carry = 0;
    r.d = (uint8_t *)malloc(m + 1);
    if (!r.d) abort();
    for (i = 0; i < m; i++) {
        unsigned s = (i < a->len ? a->d[i] : 0) + (i < b->len ? b->d[i] : 0) + carry;
        if (s >= 10) { s -= 10; carry = 1; } else carry = 0;
        r.d[i] = (uint8_t)s;
    }
    if (carry) r.d[i++] = 1;
    r.len = i;
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t *zeros = NULL;
    static size_t zcount = 0, zcap = 0;
    static uint64_t pos = 0;
    static A031325_Big x, y;
    static bool init = false;

    if (!init) {
        x.d = (uint8_t *)malloc(1); y.d = (uint8_t *)malloc(1);
        if (!x.d || !y.d) abort();
        x.d[0] = 1; x.len = 1;
        y.d[0] = 2; y.len = 1;
        zcap = 1024;
        zeros = (uint64_t *)malloc(zcap * sizeof(uint64_t));
        if (!zeros) abort();
        init = true;
    }

    while ((uint64_t)zcount < (uint64_t)n) {
        size_t i;
        for (i = x.len; i-- > 0; ) {
            pos++;
            if (x.d[i] == 0) {
                if (zcount == zcap) {
                    zcap *= 2;
                    zeros = (uint64_t *)realloc(zeros, zcap * sizeof(uint64_t));
                    if (!zeros) abort();
                }
                zeros[zcount++] = pos;
            }
        }
        A031325_Big z = A031325_add(&x, &y);
        free(x.d);
        x = y;
        y = z;
    }
    return (seq_t)zeros[(size_t)(n - 1)];
}
