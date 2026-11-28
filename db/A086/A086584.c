/*
 * A086584  a(n) = A086582(2^n-1) for n>=0.
 * https://oeis.org/A086584
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A086582(2^n-1), where A086582(0) = 1 and, for each m =
 *            2^k, A086582(m+i) = Sum_{j=0..i} A086582(j)*A086582(i-j) for 0
 *            <= i < m
 * Range:     u8 n <= 5, u16 n <= 6, u32 n <= 8, u64 n <= 10, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A086584_buf = NULL;
static idx_t A086584_len = 0;
static idx_t A086584_cap = 0;

static void A086584_grow(idx_t need)
{
    if (A086584_cap >= need) return;
    idx_t nc = A086584_cap ? A086584_cap : 16;
    while (nc < need) nc <<= 1;
    seq_t *p = mem_resize(seq_t, A086584_buf, (size_t)nc);
    if (!p) abort();
    A086584_buf = p;
    A086584_cap = nc;
}

/* Ensure first `target` terms (target a power of two) of A086582 are cached. */
static void A086584_fill(idx_t target)
{
    if (A086584_len == 0) {
        A086584_grow(16);
        A086584_buf[0] = (seq_t)1;
        A086584_len = 1;
    }
    while (A086584_len < target) {
        idx_t block = A086584_len;
        A086584_grow(block * 2);
        for (idx_t i = 0; i < block; ++i) {
            seq_t s = 0;
            for (idx_t j = 0; j <= i; ++j)
                s += A086584_buf[j] * A086584_buf[i - j];
            A086584_buf[block + i] = s;
        }
        A086584_len = block * 2;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n >= 40) return (seq_t)0;
    idx_t m = ((idx_t)1) << (n - 1);
    A086584_fill(m);
    /* term at index 2m-1 = m + (m-1): convolution at i = m-1 */
    seq_t s = 0;
    for (idx_t j = 0; j < m; ++j)
        s += A086584_buf[j] * A086584_buf[m - 1 - j];
    return s;
}
