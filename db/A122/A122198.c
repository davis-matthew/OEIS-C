/*
 * A122198  Permutation of natural numbers: a recursed variant of A122155.
 * https://oeis.org/A122198
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0, otherwise a(n) = A122155(A053644(n)+a(A053645(n))),
 *            where A053644(n)=2^floor(log2 n), A053645(n)=n-A053644(n)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A122155_a(seq_t x)
{
    if (x == 0) return (seq_t)0;
    seq_t p = 1;
    while (p <= x / 2) p <<= 1;
    if (x == p) return x;
    return p * 2 - (x - p);
}

static seq_t rec_a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t p = 1;
    while (p <= (n >> 1)) p <<= 1;
    seq_t rest = rec_a(n - p);
    seq_t x = (seq_t)p + rest;
    return A122155_a(x);
}

seq_t a(idx_t n)
{
    return rec_a(n);
}
