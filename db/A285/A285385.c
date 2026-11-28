/*
 * A285385  Positions of 1 in A285384; complement of A072939.
 * https://oeis.org/A285385
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A285384 (limiting word of
 *            0->11, 1->01); computed by scanning positions
 * Range:     u8 n <= 170, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static inline seq_t A285384_get_symbol(idx_t depth, idx_t pos)
{
    if (depth == 0)
        return (seq_t)0;
    idx_t parent = (pos + 1) >> 1;
    seq_t parent_sym = A285384_get_symbol(depth - 1, parent);
    if (parent_sym == 0)
        return (seq_t)1;
    else
        return (pos & 1) ? (seq_t)0 : (seq_t)1;
}

static seq_t A285384_a(idx_t n)
{
    if (n == 1)
        return (seq_t)1;
    idx_t k = 0;
    idx_t lim = (idx_t)1;
    while (lim < n) {
        lim <<= 1;
        ++k;
    }
    if (k == 0)
        k = 1;
    return A285384_get_symbol(k, n);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t pos = 0;
    while (count < n) {
        ++pos;
        if (A285384_a(pos) == (seq_t)1)
            ++count;
    }
    return (seq_t)pos;
}
