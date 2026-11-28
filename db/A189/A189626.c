/*
 * A189626  Positions of 1 in A189624; complement of A189625.
 * https://oeis.org/A189626
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A189624, the fixed point of
 *            0->001, 1->10 (computed by iterating the morphism)
 * Range:     u8 n <= 55, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A189626_w = NULL;
static uint64_t A189626_len = 0;
static uint64_t *A189626_pos = NULL;
static uint64_t A189626_cnt = 0;

static void A189626_index(void)
{
    uint64_t c = 0, i;
    free(A189626_pos);
    for (i = 0; i < A189626_len; i++) if (A189626_w[i]) c++;
    A189626_pos = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
    A189626_cnt = 0;
    for (i = 0; i < A189626_len; i++)
        if (A189626_w[i]) A189626_pos[A189626_cnt++] = i + 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A189626_len == 0) {
        A189626_w = (unsigned char *)malloc(1);
        A189626_w[0] = 0;
        A189626_len = 1;
        A189626_index();
    }
    while (A189626_cnt < (uint64_t)n) {
        uint64_t nl = 0, i, p = 0;
        for (i = 0; i < A189626_len; i++) nl += A189626_w[i] ? 2 : 3;
        unsigned char *nw = (unsigned char *)malloc(nl);
        for (i = 0; i < A189626_len; i++) {
            if (A189626_w[i]) { nw[p++] = 1; nw[p++] = 0; }
            else { nw[p++] = 0; nw[p++] = 0; nw[p++] = 1; }
        }
        free(A189626_w);
        A189626_w = nw;
        A189626_len = nl;
        A189626_index();
    }
    return (seq_t)A189626_pos[n - 1];
}
