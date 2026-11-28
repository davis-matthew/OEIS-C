/*
 * A191264  Positions of 2 in A191261.
 * https://oeis.org/A191264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 2 in A191261, the fixed point of
 *            0->01, 1->002, 2->01 (computed by expanding the word)
 * Range:     u8 n <= 33, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

static unsigned char *A191264_w = NULL;
static size_t A191264_len = 0;
static size_t *A191264_pos = NULL;
static size_t A191264_cnt = 0;

static void A191264_expand(void) {
    if (A191264_w == NULL) {
        A191264_w = (unsigned char *)malloc(1);
        A191264_w[0] = 0;
        A191264_len = 1;
    }
    size_t nl = 0;
    for (size_t i = 0; i < A191264_len; ++i)
        nl += (A191264_w[i] == 1) ? 3 : 2;
    unsigned char *nw = (unsigned char *)malloc(nl);
    size_t p = 0;
    for (size_t i = 0; i < A191264_len; ++i) {
        if (A191264_w[i] == 1) {
            nw[p++] = 0; nw[p++] = 0; nw[p++] = 2;
        } else {
            nw[p++] = 0; nw[p++] = 1;
        }
    }
    free(A191264_w);
    A191264_w = nw;
    A191264_len = nl;
    /* rebuild positions of 2 */
    size_t c = 0;
    for (size_t i = 0; i < nl; ++i)
        if (nw[i] == 2) ++c;
    free(A191264_pos);
    A191264_pos = (size_t *)malloc((c ? c : 1) * sizeof(size_t));
    c = 0;
    for (size_t i = 0; i < nl; ++i)
        if (nw[i] == 2) A191264_pos[c++] = i + 1;
    A191264_cnt = c;
}

seq_t a(idx_t n) {
    while (A191264_cnt < (size_t)n)
        A191264_expand();
    return (seq_t)A191264_pos[(size_t)(n - 1)];
}
