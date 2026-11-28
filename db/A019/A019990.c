/*
 * A019990  Indices n such that A307672(2*n) = 2.
 * https://oeis.org/A019990
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th (n>=0) index m>=1 in increasing order with
 *            A307672(2*m) = 2, where A307672(0)=0 and A307672(m) =
 *            morph[A307672(floor((m+1)/3))][(m+1) mod 3], found by a linear
 *            search
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

static const unsigned A019990_morph[6][3] = {
    {5, 0, 1},
    {2, 1, 0},
    {1, 2, 3},
    {4, 3, 2},
    {3, 4, 5},
    {0, 5, 4}
};

static unsigned A019990_f(idx_t m)
{
    if (m == 0)
        return 0;
    unsigned r = (unsigned)(m % 3);
    idx_t i = m / 3 + (r >= 2 ? 1 : 0);
    unsigned d = (r + 1) % 3;
    return A019990_morph[A019990_f(i)][d];
}

static idx_t *A019990_terms = NULL;
static size_t A019990_cnt = 0;
static size_t A019990_cap = 0;
static idx_t A019990_next = 1;

seq_t a(idx_t n)
{
    while (A019990_cnt <= (size_t)n) {
        idx_t m = A019990_next++;
        if (A019990_f(2 * m) == 2) {
            if (A019990_cnt == A019990_cap) {
                size_t nc = A019990_cap ? A019990_cap * 2 : 256;
                A019990_terms = (idx_t *)realloc(A019990_terms, nc * sizeof(idx_t));
                A019990_cap = nc;
            }
            A019990_terms[A019990_cnt++] = m;
        }
    }
    return (seq_t)A019990_terms[(size_t)n];
}
