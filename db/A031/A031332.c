/*
 * A031332  Position of n-th 7 in A031324.
 * https://oeis.org/A031332
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = 0-based position of the n-th digit 7 in the
 *            concatenation of the decimal digits of F(1), F(2), F(3), ... =
 *            1,1,2,3,5,8,1,3,
 * Range:     u8 n <= 28, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef struct {
    uint8_t *digits;
    size_t   len;
} A031332_Big;

static void A031332_big_from_uint(A031332_Big *b, uint64_t v)
{
    b->len    = 0;
    b->digits = (uint8_t*)malloc(24);
    if (!b->digits) abort();
    do {
        b->digits[b->len++] = (uint8_t)(v % 10);
        v /= 10;
    } while (v > 0);
}

static A031332_Big A031332_big_add(const A031332_Big *a, const A031332_Big *b)
{
    A031332_Big r;
    size_t i, maxlen = a->len > b->len ? a->len : b->len;
    r.digits = (uint8_t*)malloc(maxlen + 1);
    if (!r.digits) abort();
    uint8_t carry = 0;
    for (i = 0; i < maxlen; ++i) {
        uint8_t da = (i < a->len) ? a->digits[i] : 0;
        uint8_t db = (i < b->len) ? b->digits[i] : 0;
        uint8_t s  = (uint8_t)(da + db + carry);
        r.digits[i] = (uint8_t)(s % 10);
        carry = (uint8_t)(s / 10);
    }
    if (carry) {
        r.digits[i++] = carry;
    }
    r.len = i;
    return r;
}

seq_t a(idx_t n)
{
    static uint64_t *pos = NULL;      /* 0-based positions of 7s */
    static size_t    npos = 0, pcap = 0;
    static uint64_t  next_pos = 0;    /* 0-based position of next digit */
    static A031332_Big fprev, fcurr;
    static bool initialized = false;

    if (!initialized) {
        A031332_big_from_uint(&fprev, 1);  /* F(1) */
        A031332_big_from_uint(&fcurr, 1);  /* F(2) */
        next_pos = 2;                      /* digits '1','1' at positions 0,1 */
        pcap = 64;
        pos = (uint64_t*)malloc(pcap * sizeof(uint64_t));
        if (!pos) abort();
        initialized = true;
    }

    while (npos < (size_t)n) {
        A031332_Big next = A031332_big_add(&fprev, &fcurr);
        for (size_t i = next.len; i-- > 0; ) {
            if (next.digits[i] == 7) {
                if (npos == pcap) {
                    pcap <<= 1;
                    uint64_t *t = (uint64_t*)realloc(pos, pcap * sizeof(uint64_t));
                    if (!t) abort();
                    pos = t;
                }
                pos[npos++] = next_pos;
            }
            next_pos++;
        }
        free(fprev.digits);
        fprev = fcurr;
        fcurr = next;
    }

    return (seq_t)pos[(size_t)n - 1];
}
