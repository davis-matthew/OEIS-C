/*
 * A285134  Positions of 0 in A285133; complement of A285135.
 * https://oeis.org/A285134
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285133, the fixed point of s^2
 *            (s: 0->10, 1->0001) starting from 0; computed by generating the
 *            word and scanning
 * Range:     u8 n <= 161, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>

static unsigned char *A285134_w = NULL;
static size_t A285134_len = 0;

static void A285134_grow(void)
{
    static const unsigned char b0[6] = {0,0,0,1,1,0};
    static const unsigned char b1[10] = {1,0,1,0,1,0,0,0,0,1};
    size_t i, p = 0, nl = 0;
    unsigned char *nw;
    if (A285134_w == NULL) {
        A285134_w = (unsigned char *)malloc(1);
        A285134_w[0] = 0;
        A285134_len = 1;
    }
    for (i = 0; i < A285134_len; i++) nl += A285134_w[i] ? 10 : 6;
    nw = (unsigned char *)malloc(nl);
    for (i = 0; i < A285134_len; i++) {
        if (A285134_w[i] == 0) { memcpy(nw + p, b0, 6); p += 6; }
        else { memcpy(nw + p, b1, 10); p += 10; }
    }
    free(A285134_w);
    A285134_w = nw;
    A285134_len = nl;
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    size_t i, zeros;
    for (;;) {
        if (A285134_w != NULL) {
            zeros = 0;
            for (i = 0; i < A285134_len; i++) {
                if (A285134_w[i] == 0) {
                    zeros++;
                    if (zeros == target) return (seq_t)(i + 1);
                }
            }
        }
        A285134_grow();
    }
}
