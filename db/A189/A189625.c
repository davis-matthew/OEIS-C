/*
 * A189625  Positions of 0 in A189624; complement of A189626.
 * https://oeis.org/A189625
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189624, the fixed point of the
 *            morphism 0->001, 1->10 (computed by iterating the morphism and
 *            counting zeros)
 * Range:     u8 n <= 83, u16 n <= 83, u32 n <= 83, u64 n <= 83, u128 n <= 83,
 *            big any n
 * Validated: partial, pass, 83 terms through n = 83 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static idx_t *A189625_pos = NULL;
static idx_t A189625_cnt = 0;

static void A189625_build(idx_t need)
{
    idx_t target = need * 2 + 16;
    idx_t len = 1;
    idx_t cap = 1;
    unsigned char *w = (unsigned char *)malloc(1);
    if (!w) return;
    w[0] = 0;
    while (len < target) {
        idx_t nl = 0;
        for (idx_t i = 0; i < len; ++i) nl += w[i] == 0 ? 3 : 2;
        unsigned char *nw = (unsigned char *)malloc((size_t)nl);
        if (!nw) { free(w); return; }
        idx_t p = 0;
        for (idx_t i = 0; i < len; ++i) {
            if (w[i] == 0) { nw[p++] = 0; nw[p++] = 0; nw[p++] = 1; }
            else { nw[p++] = 1; nw[p++] = 0; }
        }
        free(w);
        w = nw;
        len = nl;
        cap = nl;
    }
    (void)cap;
    idx_t c = 0;
    for (idx_t i = 0; i < len; ++i) if (w[i] == 0) ++c;
    idx_t *np = (idx_t *)malloc((size_t)c * sizeof(idx_t));
    if (!np) { free(w); return; }
    idx_t k = 0;
    for (idx_t i = 0; i < len; ++i) if (w[i] == 0) np[k++] = i + 1;
    free(w);
    free(A189625_pos);
    A189625_pos = np;
    A189625_cnt = c;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (n > A189625_cnt) {
        idx_t need = n;
        if (need < 2 * A189625_cnt) need = 2 * A189625_cnt;
        A189625_build(need);
        if (n > A189625_cnt) return 0;
    }
    return (seq_t)A189625_pos[n - 1];
}
