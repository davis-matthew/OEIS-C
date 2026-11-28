/*
 * A019991  Indices n such that A307672(2*n) = 4.
 * https://oeis.org/A019991
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k-th index m (m = 0,1,2,...) with A307672(2*m) = 4, found
 *            by linear search; A307672(0)=0,
 *            A307672(n)=morph[A307672(floor((n+1)/3))][(n+1) mod 3], morph =
 *            {501,210,123,432,345,054}
 * Range:     u8 n <= 53, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

static const unsigned A307672_morph[6][3] = {
    {5, 0, 1},
    {2, 1, 0},
    {1, 2, 3},
    {4, 3, 2},
    {3, 4, 5},
    {0, 5, 4}
};

static unsigned A307672_a(idx_t n)
{
    unsigned ds[70];
    int k = 0;
    while (n != 0) {
        idx_t q = n / 3;
        unsigned r = (unsigned)(n % 3);
        ds[k++] = (r + 1) % 3;
        n = (r < 2) ? q : q + 1;
    }
    unsigned v = 0;
    while (k > 0) {
        k--;
        v = A307672_morph[v][ds[k]];
    }
    return v;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    for (;; m++) {
        if (A307672_a(2 * m) == 4) {
            if (count == n)
                return (seq_t)m;
            count++;
        }
    }
}
