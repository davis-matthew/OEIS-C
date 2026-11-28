/*
 * A191266  Positions of 0 in A191265.
 * https://oeis.org/A191266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A191265, the fixed point of the
 *            morphism 0->001, 1->002, 2->01 (built by iterating the morphism,
 *            then scanning)
 * Range:     u8 n <= 84, u16 n <= 84, u32 n <= 84, u64 n <= 84, u128 n <= 84,
 *            big any n
 * Validated: partial, pass, 84 terms through n = 84 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A191266_w = NULL;
static size_t A191266_len = 0;
static size_t A191266_zeros = 0;

static void A191266_grow(void)
{
    size_t i, nl = 0, pos = 0, z = 0;
    unsigned char *nw;
    if (A191266_w == NULL) {
        A191266_w = (unsigned char *)malloc(1);
        A191266_w[0] = 0;
        A191266_len = 1;
        A191266_zeros = 1;
        return;
    }
    for (i = 0; i < A191266_len; i++)
        nl += (A191266_w[i] == 2) ? 2 : 3;
    nw = (unsigned char *)malloc(nl);
    for (i = 0; i < A191266_len; i++) {
        unsigned char c = A191266_w[i];
        if (c == 0) {
            nw[pos++] = 0; nw[pos++] = 0; nw[pos++] = 1;
        } else if (c == 1) {
            nw[pos++] = 0; nw[pos++] = 0; nw[pos++] = 2;
        } else {
            nw[pos++] = 0; nw[pos++] = 1;
        }
    }
    for (i = 0; i < nl; i++)
        if (nw[i] == 0) z++;
    free(A191266_w);
    A191266_w = nw;
    A191266_len = nl;
    A191266_zeros = z;
}

seq_t a(idx_t n)
{
    size_t i, cnt = 0;
    if (n < 1) return 0;
    if (A191266_w == NULL) A191266_grow();
    while (A191266_zeros < (size_t)n)
        A191266_grow();
    for (i = 0; i < A191266_len; i++) {
        if (A191266_w[i] == 0) {
            cnt++;
            if (cnt == (size_t)n)
                return (seq_t)(i + 1);
        }
    }
    return 0;
}
