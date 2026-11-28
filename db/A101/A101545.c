/*
 * A101545  Inverse permutation to A101544.
 * https://oeis.org/A101545
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A101544 (inverse permutation); computed
 *            by generating A101544 block by block (a, b = two smallest
 *            unused, then a+b) until n appears
 * Range:     u8 n <= 213, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *A101545_pos = NULL;   /* pos[v] = 1-based position of value v, 0 if unplaced */
static size_t A101545_cap = 0;
static size_t A101545_next = 1;        /* smallest value that may be unused */
static uint64_t A101545_len = 0;       /* terms generated so far */

static void A101545_ensure(size_t idx)
{
    if (idx >= A101545_cap) {
        size_t nc = A101545_cap ? A101545_cap : 256;
        while (nc <= idx) nc <<= 1;
        uint64_t *t = (uint64_t *)realloc(A101545_pos, nc * sizeof(uint64_t));
        if (!t) abort();
        memset(t + A101545_cap, 0, (nc - A101545_cap) * sizeof(uint64_t));
        A101545_pos = t;
        A101545_cap = nc;
    }
}

static size_t A101545_take(void)
{
    for (;;) {
        A101545_ensure(A101545_next);
        if (!A101545_pos[A101545_next]) break;
        ++A101545_next;
    }
    return A101545_next;
}

seq_t a(idx_t n)
{
    size_t v = (size_t)n;
    if (v == 0) return 0;
    A101545_ensure(v);
    while (!A101545_pos[v]) {
        size_t x = A101545_take();
        A101545_pos[x] = ++A101545_len;
        size_t y = A101545_take();
        A101545_pos[y] = ++A101545_len;
        size_t c = x + y;
        A101545_ensure(c);
        A101545_pos[c] = ++A101545_len;
    }
    return (seq_t)A101545_pos[v];
}
