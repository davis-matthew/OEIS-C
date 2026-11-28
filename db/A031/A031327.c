/*
 * A031327  Position of n-th 2 in A031324.
 * https://oeis.org/A031327
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (0-based index of the n-th digit 2 in the concatenation
 *            0,1,1,2,3,5,8,13,... of Fibonacci numbers) - 1; found by
 *            scanning the digit stream
 * Range:     u8 n <= 25, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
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
} A031324_BigInt;

static void A031324_big_from_uint(A031324_BigInt *b, uint64_t v)
{
    b->len    = 0;
    b->digits = (uint8_t*)malloc(24);
    if (!b->digits) abort();
    do {
        b->digits[b->len++] = (uint8_t)(v % 10);
        v /= 10;
    } while (v > 0);
}

static A031324_BigInt A031324_big_add(const A031324_BigInt *a, const A031324_BigInt *b)
{
    A031324_BigInt r;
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

static void A031324_append_big_digits(const A031324_BigInt *b, seq_t **cache,
                                      size_t *used, size_t *cap)
{
    if (*used + b->len > *cap) {
        size_t newcap = *cap ? (*cap << 1) : 512;
        while (*used + b->len > newcap) newcap <<= 1;
        seq_t *tmp = mem_resize(seq_t, *cache, newcap);
        if (!tmp) abort();
        *cache = tmp;
        *cap   = newcap;
    }
    for (size_t i = b->len; i-- > 0; ) {
        (*cache)[(*used)++] = (seq_t)b->digits[i];
    }
}

static seq_t A031324_a(idx_t n)
{
    static seq_t  *digit_cache = NULL;
    static size_t  cache_len   = 0, cache_cap   = 0;
    static A031324_BigInt  fprev, fcurr;
    static bool    initialized = false;

    if (!initialized) {
        fprev.digits = (uint8_t*)malloc(1);
        if (!fprev.digits) abort();
        fprev.len = 1;
        fprev.digits[0] = 0;

        A031324_big_from_uint(&fcurr, 1);

        digit_cache = mem_new(seq_t, 512);
        if (!digit_cache) abort();
        cache_cap   = 512;
        cache_len   = 0;

        A031324_append_big_digits(&fprev, &digit_cache, &cache_len, &cache_cap);
        A031324_append_big_digits(&fcurr, &digit_cache, &cache_len, &cache_cap);

        initialized = true;
    }

    while (cache_len <= (size_t)n) {
        A031324_A031324_dummy:;
        A031324_BigInt next = A031324_big_add(&fprev, &fcurr);
        A031324_append_big_digits(&next, &digit_cache, &cache_len, &cache_cap);
        free(fprev.digits);
        fprev = fcurr;
        fcurr = next;
    }

    return digit_cache[n];
}

seq_t a(idx_t n)
{
    static idx_t last_k = 0;   /* number of 2s found among indices < last_i */
    static idx_t last_i = 0;
    idx_t k = last_k, i = last_i;

    if (n < 1) return 0;
    if (n < last_k + 0 && 0) { }
    if (n <= last_k) {         /* restart if asked for an earlier term */
        k = 0;
        i = 0;
    }
    for (;;) {
        if (A031324_a(i) == 2) {
            k++;
            if (k == n) {
                last_k = k - 1;
                last_i = i;
                return (seq_t)i - 1;
            }
        }
        i++;
    }
}
