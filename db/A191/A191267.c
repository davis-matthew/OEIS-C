/*
 * A191267  Positions of 1 in A191265.
 * https://oeis.org/A191267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A191265, the fixed point of
 *            0->001, 1->002, 2->01 starting from 0 (computed by iterating the
 *            morphism)
 * Range:     u8 n <= 66, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A191267_w = NULL;
static size_t A191267_len = 0;
static idx_t *A191267_pos = NULL;
static size_t A191267_np = 0;

static void A191267_build(size_t need)
{
    size_t i, cnt;
    if (A191267_len == 0) {
        A191267_w = (unsigned char *)malloc(1);
        A191267_w[0] = 0;
        A191267_len = 1;
    }
    for (;;) {
        cnt = 0;
        for (i = 0; i < A191267_len; i++)
            if (A191267_w[i] == 1) cnt++;
        if (cnt >= need) break;
        size_t nl = 0;
        for (i = 0; i < A191267_len; i++)
            nl += (A191267_w[i] == 2) ? 2 : 3;
        unsigned char *nw = (unsigned char *)malloc(nl);
        size_t p = 0;
        for (i = 0; i < A191267_len; i++) {
            unsigned char c = A191267_w[i];
            nw[p++] = 0;
            if (c == 0) { nw[p++] = 0; nw[p++] = 1; }
            else if (c == 1) { nw[p++] = 0; nw[p++] = 2; }
            else { nw[p++] = 1; }
        }
        free(A191267_w);
        A191267_w = nw;
        A191267_len = nl;
    }
    free(A191267_pos);
    A191267_pos = (idx_t *)malloc(cnt * sizeof(idx_t));
    A191267_np = 0;
    for (i = 0; i < A191267_len; i++)
        if (A191267_w[i] == 1)
            A191267_pos[A191267_np++] = (idx_t)(i + 1);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A191267_np)
        A191267_build((size_t)n);
    return (seq_t)A191267_pos[n - 1];
}
