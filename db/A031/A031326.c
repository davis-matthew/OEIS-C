/*
 * A031326  Position of n-th 1 in A031324.
 * https://oeis.org/A031326
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (position of the n-th digit 1 in the concatenation of
 *            Fibonacci numbers F(2),F(3),...) = 1,1,2,3,5,8,13,...; found by
 *            scanning the digit stream (A031324 shifted by one)
 * Range:     u8 n <= 41, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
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
} A031326_Big;

static void A031326_from_uint(A031326_Big *b, uint64_t v)
{
    b->len    = 0;
    b->digits = (uint8_t*)malloc(24);
    if (!b->digits) abort();
    do {
        b->digits[b->len++] = (uint8_t)(v % 10);
        v /= 10;
    } while (v > 0);
}

static A031326_Big A031326_add(const A031326_Big *a, const A031326_Big *b)
{
    A031326_Big r;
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

/* Digit stream of F(2)=1, F(3)=2, F(5)... stored as bytes (0-indexed). */
static uint8_t *A031326_cache = NULL;
static size_t   A031326_used = 0, A031326_cap = 0;
static A031326_Big A031326_fprev, A031326_fcurr;
static bool A031326_init = false;

static void A031326_append(const A031326_Big *b)
{
    if (A031326_used + b->len > A031326_cap) {
        size_t newcap = A031326_cap ? A031326_cap * 2 : 1024;
        while (newcap < A031326_used + b->len) newcap *= 2;
        uint8_t *tmp = (uint8_t*)realloc(A031326_cache, newcap);
        if (!tmp) abort();
        A031326_cache = tmp;
        A031326_cap = newcap;
    }
    for (size_t i = b->len; i-- > 0; )
        A031326_cache[A031326_used++] = b->digits[i];
}

static void A031326_extend(void)
{
    if (!A031326_init) {
        A031326_from_uint(&A031326_fprev, 1);  /* F(1) */
        A031326_from_uint(&A031326_fcurr, 1);  /* F(2) */
        A031326_append(&A031326_fcurr);        /* stream starts with F(2) */
        A031326_init = true;
    }
    A031326_Big next = A031326_add(&A031326_fprev, &A031326_fcurr);
    A031326_append(&next);
    free(A031326_fprev.digits);
    A031326_fprev = A031326_fcurr;
    A031326_fcurr = next;
}

/* Memo of positions of 1s (1-indexed). */
static idx_t *A031326_pos = NULL;
static size_t A031326_npos = 0, A031326_pcap = 0, A031326_scanned = 0;

seq_t a(idx_t n)
{
    while (A031326_npos < (size_t)n) {
        while (A031326_scanned >= A031326_used) A031326_extend();
        if (A031326_cache[A031326_scanned] == 1) {
            if (A031326_npos == A031326_pcap) {
                size_t nc = A031326_pcap ? A031326_pcap * 2 : 256;
                idx_t *t = (idx_t*)realloc(A031326_pos, nc * sizeof(idx_t));
                if (!t) abort();
                A031326_pos = t;
                A031326_pcap = nc;
            }
            A031326_pos[A031326_npos++] = (idx_t)(A031326_scanned + 1);
        }
        A031326_scanned++;
    }
    return (seq_t)A031326_pos[n - 1];
}
