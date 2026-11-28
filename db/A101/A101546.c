/*
 * A101546  a(n) = A101544(A101544(n)).
 * https://oeis.org/A101546
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A101544(A101544(n)); A101544 built by a greedy block
 *            construction (two smallest unused values, then their sum)
 * Range:     u8 n <= 95, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A101544_seq = NULL;
static size_t A101544_len = 0;
static size_t A101544_cap = 0;

static uint8_t *A101544_used = NULL;
static size_t A101544_used_len = 0;

static seq_t A101544_next = 1;

static void A101544_ensure(seq_t v)
{
    size_t idx = (size_t)v;
    if (idx >= A101544_used_len) {
        size_t newlen = A101544_used_len ? A101544_used_len * 2 : 128;
        while (newlen <= idx) newlen <<= 1;
        uint8_t *tmp = (uint8_t *)realloc(A101544_used, newlen);
        if (!tmp) abort();
        memset(tmp + A101544_used_len, 0, newlen - A101544_used_len);
        A101544_used = tmp;
        A101544_used_len = newlen;
    }
}

static void A101544_extend(size_t n)
{
    while (A101544_len < n) {
        while (1) {
            A101544_ensure(A101544_next);
            if (!A101544_used[(size_t)A101544_next]) break;
            ++A101544_next;
        }
        seq_t x = A101544_next;
        A101544_used[(size_t)x] = 1;

        ++A101544_next;
        while (1) {
            A101544_ensure(A101544_next);
            if (!A101544_used[(size_t)A101544_next]) break;
            ++A101544_next;
        }
        seq_t y = A101544_next;
        A101544_used[(size_t)y] = 1;

        seq_t c = x + y;
        A101544_ensure(c);
        A101544_used[(size_t)c] = 1;

        if (A101544_len + 3 > A101544_cap) {
            A101544_cap = A101544_cap ? A101544_cap * 2 : 16;
            seq_t *tmp = mem_resize(seq_t, A101544_seq, A101544_cap);
            if (!tmp) abort();
            A101544_seq = tmp;
        }
        A101544_seq[A101544_len++] = x;
        A101544_seq[A101544_len++] = y;
        A101544_seq[A101544_len++] = c;
    }
}

static seq_t A101544_a(size_t n)
{
    A101544_extend(n);
    return A101544_seq[n - 1];
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    seq_t inner = A101544_a((size_t)n);
    return A101544_a((size_t)inner);
}
