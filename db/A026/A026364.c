/*
 * A026364  a(n) = greatest k such that s(k) = n, where s = A026362.
 * https://oeis.org/A026364
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the fixed point 1011110110...
 *            of the morphism 0->11, 1->101 (computed by iterating the
 *            morphism)
 * Range:     u8 n <= 68, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static unsigned char *w = NULL;
    static size_t len = 0;
    static uint64_t *z = NULL;
    static size_t zc = 0;

    if (n < 1) return 0;
    if (w == NULL) {
        w = (unsigned char *)malloc(3);
        if (!w) abort();
        w[0] = 1; w[1] = 0; w[2] = 1;
        len = 3;
        zc = 0;
    }
    while (zc < (size_t)n) {
        size_t nl = 0;
        for (size_t i = 0; i < len; i++) nl += w[i] ? 3 : 2;
        unsigned char *nw = (unsigned char *)malloc(nl);
        if (!nw) abort();
        size_t p = 0;
        for (size_t i = 0; i < len; i++) {
            if (w[i]) { nw[p++] = 1; nw[p++] = 0; nw[p++] = 1; }
            else { nw[p++] = 1; nw[p++] = 1; }
        }
        free(w);
        w = nw;
        len = nl;
        size_t c = 0;
        for (size_t i = 0; i < len; i++) if (!w[i]) c++;
        free(z);
        z = (uint64_t *)malloc((c + 1) * sizeof(uint64_t));
        if (!z) abort();
        size_t k = 0;
        for (size_t i = 0; i < len; i++) if (!w[i]) z[k++] = (uint64_t)i + 1;
        zc = c;
    }
    return (seq_t)z[(size_t)n - 1];
}
