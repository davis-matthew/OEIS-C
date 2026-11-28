/*
 * A108789  Decimal equivalents of A108787.
 * https://oeis.org/A108789
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, base
 * Formula:   a(1)=1; a(n) = a(n-1) + b_{n-1}, where b_k is the k-th bit of
 *            the concatenated binary expansions of a(1), a(2), ...; a(n) is
 *            the decimal value of that term
 * Range:     u8 n <= 458, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *vals = NULL;
    static size_t vals_cap = 0;
    static size_t vals_len = 0;
    static char *bits = NULL;
    static size_t bits_cap = 0;
    static size_t bits_len = 0;

    if (n == 0) return (seq_t)0;

    if (vals_len == 0) {
        vals_cap = 64;
        vals = mem_new(seq_t, vals_cap);
        bits_cap = 256;
        bits = (char *)malloc(bits_cap);
        if (!vals || !bits) abort();
        vals[0] = (seq_t)1;
        vals_len = 1;
        bits[0] = 1;
        bits_len = 1;
    }

    while (vals_len < (size_t)n) {
        size_t cur = vals_len;
        seq_t next = vals[cur - 1] + (seq_t)(int)bits[cur - 1];

        if (cur >= vals_cap) {
            size_t nc = vals_cap * 2;
            seq_t *t = mem_resize(seq_t, vals, nc);
            if (!t) abort();
            vals = t;
            vals_cap = nc;
        }
        vals[cur] = next;
        vals_len++;

        /* append binary digits of next, MSB first */
        char tmpb[200];
        int k = 0;
        seq_t x = next;
        while (x != (seq_t)0) {
            tmpb[k++] = (char)(int)(x & 1);
            x >>= 1;
        }
        if (k == 0) tmpb[k++] = 0;
        if (bits_len + (size_t)k > bits_cap) {
            size_t nc = bits_cap * 2;
            while (nc < bits_len + (size_t)k) nc *= 2;
            char *t = (char *)realloc(bits, nc);
            if (!t) abort();
            bits = t;
            bits_cap = nc;
        }
        while (k > 0) bits[bits_len++] = tmpb[--k];
    }

    return vals[(size_t)n - 1];
}
