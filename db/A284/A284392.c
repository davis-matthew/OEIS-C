/*
 * A284392  Positions of 0 in A284391; complement of A284393.
 * https://oeis.org/A284392
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = -1 + A284389(n+2), where A284389 lists positions of 0 in
 *            the fixed point of 0->001, 1->11001 (computed by iterating the
 *            morphism and scanning)
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>

seq_t a(idx_t n)
{
    size_t target = (size_t)n + 2;
    size_t len = 1, zeros = 1, i, pos, nl, z;
    unsigned char *w = (unsigned char *)malloc(1);
    unsigned char *nw;
    if (!w) abort();
    w[0] = 0;
    while (zeros < target) {
        nl = 0;
        for (i = 0; i < len; ++i) nl += (w[i] == 0) ? 3 : 5;
        nw = (unsigned char *)malloc(nl);
        if (!nw) abort();
        pos = 0;
        z = 0;
        for (i = 0; i < len; ++i) {
            if (w[i] == 0) {
                nw[pos++] = 0; nw[pos++] = 0; nw[pos++] = 1;
            } else {
                nw[pos++] = 1; nw[pos++] = 1; nw[pos++] = 0;
                nw[pos++] = 0; nw[pos++] = 1;
            }
        }
        for (i = 0; i < nl; ++i) if (nw[i] == 0) ++z;
        free(w);
        w = nw;
        len = nl;
        zeros = z;
    }
    {
        size_t cnt = 0;
        size_t res = 0;
        for (i = 0; i < len; ++i) {
            if (w[i] == 0) {
                if (++cnt == target) { res = i; break; }  /* position i+1, minus 1 */
            }
        }
        free(w);
        return (seq_t)res;
    }
}
