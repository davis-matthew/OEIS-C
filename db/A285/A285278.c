/*
 * A285278  Positions of 0 in A285277; complement of A285279.
 * https://oeis.org/A285278
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285277, the fixed point of
 *            0->10, 1->0111 starting from 1 (found by direct generation of
 *            the word)
 * Range:     u8 n <= 76, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint8_t *A285278_phi(const uint8_t *w, size_t len, size_t *outlen)
{
    size_t nl = 0, i, p = 0;
    for (i = 0; i < len; ++i) nl += w[i] ? 4 : 2;
    uint8_t *r = (uint8_t *)malloc(nl);
    if (!r) return 0;
    for (i = 0; i < len; ++i) {
        if (w[i]) { r[p++] = 0; r[p++] = 1; r[p++] = 1; r[p++] = 1; }
        else      { r[p++] = 1; r[p++] = 0; }
    }
    *outlen = nl;
    return r;
}

seq_t a(idx_t n)
{
    uint8_t *w = (uint8_t *)malloc(1);
    if (!w) return (seq_t)0;
    w[0] = 1;
    size_t len = 1;
    for (;;) {
        size_t i, z = 0;
        for (i = 0; i < len; ++i) if (!w[i]) ++z;
        if ((idx_t)z >= n) break;
        for (int k = 0; k < 2; ++k) {
            size_t nl;
            uint8_t *r = A285278_phi(w, len, &nl);
            free(w);
            if (!r) return (seq_t)0;
            w = r;
            len = nl;
        }
    }
    idx_t cnt = 0;
    seq_t res = 0;
    for (size_t i = 0; i < len; ++i) {
        if (!w[i]) {
            ++cnt;
            if (cnt == n) { res = (seq_t)(i + 1); break; }
        }
    }
    free(w);
    return res;
}
