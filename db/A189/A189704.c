/*
 * A189704  Positions of 1 in A189702; complement of A189703.
 * https://oeis.org/A189704
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in the fixed point of the morphism
 *            0->011, 1->10 (A189702), starting from 0; computed by iterating
 *            the morphism
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A189704_w = NULL;
static size_t A189704_len = 0;
static size_t A189704_ones = 0;

static void A189704_grow(void)
{
    size_t nl = 0, i, p = 0, no = 0;
    unsigned char *nw;
    for (i = 0; i < A189704_len; i++)
        nl += A189704_w[i] ? 2 : 3;
    nw = (unsigned char *)malloc(nl);
    if (!nw) abort();
    for (i = 0; i < A189704_len; i++) {
        if (A189704_w[i]) {
            nw[p++] = 1; nw[p++] = 0; no++;
        } else {
            nw[p++] = 0; nw[p++] = 1; nw[p++] = 1; no += 2;
        }
    }
    free(A189704_w);
    A189704_w = nw;
    A189704_len = nl;
    A189704_ones = no;
}

seq_t a(idx_t n)
{
    size_t i, cnt = 0;
    if (!A189704_w) {
        A189704_w = (unsigned char *)malloc(1);
        if (!A189704_w) abort();
        A189704_w[0] = 0;
        A189704_len = 1;
        A189704_ones = 0;
    }
    while ((idx_t)A189704_ones < n)
        A189704_grow();
    for (i = 0; i < A189704_len; i++) {
        if (A189704_w[i]) {
            cnt++;
            if ((idx_t)cnt == n)
                return (seq_t)(i + 1);
        }
    }
    return 0;
}
