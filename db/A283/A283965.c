/*
 * A283965  Positions of 1 in A283963; complement of A283964.
 * https://oeis.org/A283965
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in the fixed point of 0->1,
 *            1->1010 (A283963); computed by expanding the word and scanning
 * Range:     u8 n <= 147, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned char *A283965_w = NULL;
static size_t A283965_len = 0;

static void A283965_expand(void)
{
    size_t nl = 0, i, p = 0;
    unsigned char *nw;
    for (i = 0; i < A283965_len; i++) nl += A283965_w[i] ? 4 : 1;
    nw = (unsigned char *)malloc(nl);
    for (i = 0; i < A283965_len; i++) {
        if (A283965_w[i]) {
            nw[p++] = 1; nw[p++] = 0; nw[p++] = 1; nw[p++] = 0;
        } else {
            nw[p++] = 1;
        }
    }
    free(A283965_w);
    A283965_w = nw;
    A283965_len = nl;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A283965_w == NULL) {
        A283965_w = (unsigned char *)malloc(1);
        A283965_w[0] = 1;
        A283965_len = 1;
    }
    for (;;) {
        idx_t cnt = 0;
        size_t i;
        for (i = 0; i < A283965_len; i++) {
            if (A283965_w[i]) {
                cnt++;
                if (cnt == n) return (seq_t)(i + 1);
            }
        }
        A283965_expand();
    }
}
