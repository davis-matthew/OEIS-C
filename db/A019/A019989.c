/*
 * A019989  Indices n such that A307672(2*n) = 0.
 * https://oeis.org/A019989
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th index k >= 1 with A307672(2*k) = 0, where
 *            A307672(0)=0 and A307672(m) =
 *            morph[A307672(floor((m+1)/3))][(m+1) mod 3] for m > 0 (found by
 *            a linear search over k; the k = 0 index is skipped to match the
 *            listed terms)
 * Range:     u8 n <= 58, u16 n <= 58, u32 n <= 58, u64 n <= 58, u128 n <= 58,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 58 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static const unsigned char A307672_morph[6][3] = {
    {5, 0, 1},
    {2, 1, 0},
    {1, 2, 3},
    {4, 3, 2},
    {3, 4, 5},
    {0, 5, 4}
};

static unsigned A307672_val(idx_t m)
{
    unsigned ds[64];
    int cnt = 0;
    while (m != 0) {
        idx_t q = m / 3;
        unsigned r = (unsigned)(m % 3);
        ds[cnt++] = (r + 1) % 3;
        m = (r < 2) ? q : q + 1;
    }
    unsigned v = 0;
    while (cnt > 0) {
        v = A307672_morph[v][ds[--cnt]];
    }
    return v;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    for (;;) {
        k++;
        if (A307672_val(2 * k) == 0) {
            if (count == n)
                return (seq_t)k;
            count++;
        }
    }
}
