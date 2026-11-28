/*
 * A287069  Positions of 2 in A287066.
 * https://oeis.org/A287069
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 2 in A287066, the fixed point of
 *            0->01, 1->12, 2->0 starting from 1 (computed by iterated
 *            substitution)
 * Range:     u8 n <= 63, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A287069_w = NULL;
static size_t A287069_len = 0;
static idx_t *A287069_pos = NULL;
static size_t A287069_cnt = 0;

static void A287069_rebuild(void)
{
    size_t i, c = 0;
    free(A287069_pos);
    for (i = 0; i < A287069_len; i++)
        if (A287069_w[i] == 2) c++;
    A287069_pos = (idx_t *)malloc((c + 1) * sizeof(idx_t));
    c = 0;
    for (i = 0; i < A287069_len; i++)
        if (A287069_w[i] == 2) A287069_pos[c++] = (idx_t)(i + 1);
    A287069_cnt = c;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A287069_len == 0) {
        A287069_w = (unsigned char *)malloc(1);
        A287069_w[0] = 1;
        A287069_len = 1;
        A287069_rebuild();
    }
    while ((idx_t)A287069_cnt < n) {
        size_t i, nl = 0;
        unsigned char *nw = (unsigned char *)malloc(A287069_len * 2 + 2);
        for (i = 0; i < A287069_len; i++) {
            unsigned char v = A287069_w[i];
            if (v == 0) { nw[nl++] = 0; nw[nl++] = 1; }
            else if (v == 1) { nw[nl++] = 1; nw[nl++] = 2; }
            else { nw[nl++] = 0; }
        }
        free(A287069_w);
        A287069_w = nw;
        A287069_len = nl;
        A287069_rebuild();
    }
    return (seq_t)A287069_pos[n - 1];
}
