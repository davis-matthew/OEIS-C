/*
 * A288214  Positions of 0 in A288213; complement of A288215.
 * https://oeis.org/A288214
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A288213 (fixed point of
 *            00->0010, 1->011 from 00); computed by generating the word
 * Range:     u8 n <= 129, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned char *A288214_cur = NULL;
static size_t A288214_len = 0;
static size_t A288214_zeros = 0;

static void A288214_expand(void)
{
    size_t i, nl = 0, j = 0, z = 0;
    unsigned char *nx;
    for (i = 0; i < A288214_len; ++i) {
        if (A288214_cur[i] == 0) {
            if (i + 1 < A288214_len && A288214_cur[i + 1] == 0) { nl += 4; ++i; }
            else nl += 1;
        } else nl += 3;
    }
    nx = (unsigned char *)malloc(nl);
    for (i = 0; i < A288214_len; ++i) {
        if (A288214_cur[i] == 0) {
            if (i + 1 < A288214_len && A288214_cur[i + 1] == 0) {
                nx[j++] = 0; nx[j++] = 0; nx[j++] = 1; nx[j++] = 0;
                ++i;
            } else nx[j++] = 0;
        } else {
            nx[j++] = 0; nx[j++] = 1; nx[j++] = 1;
        }
    }
    for (i = 0; i < nl; ++i) if (nx[i] == 0) ++z;
    free(A288214_cur);
    A288214_cur = nx;
    A288214_len = nl;
    A288214_zeros = z;
}

seq_t a(idx_t n)
{
    size_t i, cnt = 0;
    if (A288214_cur == NULL) {
        A288214_len = 2;
        A288214_cur = (unsigned char *)malloc(2);
        A288214_cur[0] = 0;
        A288214_cur[1] = 0;
        A288214_zeros = 2;
    }
    if (n == 0) return (seq_t)0;
    while ((idx_t)A288214_zeros < n) A288214_expand();
    for (i = 0; i < A288214_len; ++i) {
        if (A288214_cur[i] == 0) {
            ++cnt;
            if ((idx_t)cnt == n) return (seq_t)(i + 1);
        }
    }
    return (seq_t)0;
}
