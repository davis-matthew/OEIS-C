/*
 * A189627  Partial sums of A189624.
 * https://oeis.org/A189627
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A189624(k), where A189624 is the fixed point
 *            of the morphism 0->001, 1->10 (generated in place starting from
 *            "001")
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *w189627 = NULL;
static size_t w189627_len = 0, w189627_cap = 0, w189627_r = 0;

static int w189627_push(unsigned char c)
{
    if (w189627_len == w189627_cap) {
        size_t nc = w189627_cap ? w189627_cap * 2 : 1024;
        unsigned char *p = (unsigned char *)realloc(w189627, nc);
        if (!p) return 0;
        w189627 = p;
        w189627_cap = nc;
    }
    w189627[w189627_len++] = c;
    return 1;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (w189627_len == 0) {
        /* image of the first symbol 0 is 001; symbol 0 is already expanded */
        w189627_push(0); w189627_push(0); w189627_push(1);
        w189627_r = 1;
    }
    while (w189627_len < (size_t)n && w189627_r < w189627_len) {
        unsigned char c = w189627[w189627_r++];
        if (c == 0) {
            if (!w189627_push(0) || !w189627_push(0) || !w189627_push(1)) break;
        } else {
            if (!w189627_push(1) || !w189627_push(0)) break;
        }
    }
    size_t lim = (size_t)n;
    if (lim > w189627_len) lim = w189627_len;
    seq_t cnt = 0;
    for (size_t i = 0; i < lim; i++)
        if (w189627[i]) cnt += 1;
    return cnt;
}
