/*
 * A189205  Positions of 1 in A189203; complement of A189204.
 * https://oeis.org/A189205
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th 1 in A189203, where A189203(1)=0,
 *            A189203(T(k)) = A189203(k), A189203(v(k)) = 1 - A189203(k), T =
 *            A000330, v = complement of T; computed by sieving A189203
 *            iteratively and counting ones
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static unsigned char *A189205_bits = 0;
static size_t A189205_cap = 0;
static size_t A189205_len = 0;
static uint64_t A189205_k = 0;

static uint64_t A189205_tet(uint64_t k)
{
    return k * (k + 1) * (2 * k + 1) / 6;
}

static void A189205_extend(void)
{
    if (A189205_len + 2 >= A189205_cap) {
        size_t nc = A189205_cap ? A189205_cap * 2 : 1024;
        unsigned char *p = (unsigned char *)realloc(A189205_bits, nc);
        if (!p) abort();
        A189205_bits = p;
        A189205_cap = nc;
    }
    uint64_t m = (uint64_t)A189205_len + 1;
    while (A189205_tet(A189205_k + 1) <= m) A189205_k++;
    unsigned char v;
    if (m == 1) v = 0;
    else if (A189205_tet(A189205_k) == m) v = A189205_bits[A189205_k];
    else v = 1 - A189205_bits[m - A189205_k];
    A189205_len++;
    A189205_bits[m] = v;
}

seq_t a(idx_t n)
{
    static idx_t found = 0;      /* ones counted so far */
    if (A189205_len == 0 && A189205_cap == 0) {
        A189205_cap = 1024;
        A189205_bits = (unsigned char *)calloc(A189205_cap, 1);
        if (!A189205_bits) abort();
    }
    /* count ones among computed bits up to n-th, rescanning from start (O(n)) */
    idx_t cnt = 0;
    (void)found;
    size_t m = 1;
    for (;;) {
        while (A189205_len < m) A189205_extend();
        if (A189205_bits[m] == 1) {
            cnt++;
            if (cnt == n) return (seq_t)m;
        }
        m++;
    }
}
