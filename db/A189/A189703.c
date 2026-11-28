/*
 * A189703  Positions of 0 in A189702; complement of A189704.
 * https://oeis.org/A189703
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189702, the fixed point of
 *            0->011, 1->10 (computed by iterating the morphism and scanning)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static unsigned char *A189703_w = NULL;
static size_t A189703_len = 0;
static size_t A189703_zeros = 0;

static void A189703_grow(void)
{
    size_t nl = 0, i, p = 0, z = 0;
    unsigned char *nw;
    for (i = 0; i < A189703_len; i++)
        nl += A189703_w[i] ? 2 : 3;
    nw = (unsigned char *)malloc(nl);
    if (!nw) abort();
    for (i = 0; i < A189703_len; i++) {
        if (A189703_w[i] == 0) {
            nw[p++] = 0; nw[p++] = 1; nw[p++] = 1;
        } else {
            nw[p++] = 1; nw[p++] = 0;
        }
    }
    for (i = 0; i < nl; i++)
        if (nw[i] == 0) z++;
    free(A189703_w);
    A189703_w = nw;
    A189703_len = nl;
    A189703_zeros = z;
}

seq_t a(idx_t n)
{
    size_t i, cnt = 0;
    if (!A189703_w) {
        A189703_w = (unsigned char *)malloc(1);
        if (!A189703_w) abort();
        A189703_w[0] = 0;
        A189703_len = 1;
        A189703_zeros = 1;
    }
    while ((idx_t)A189703_zeros < n)
        A189703_grow();
    for (i = 0; i < A189703_len; i++) {
        if (A189703_w[i] == 0) {
            cnt++;
            if ((idx_t)cnt == n)
                return (seq_t)(i + 1);
        }
    }
    return 0;
}
