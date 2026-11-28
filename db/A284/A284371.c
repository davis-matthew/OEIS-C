/*
 * A284371  Positions of 1 in A284369; complement of A284370.
 * https://oeis.org/A284371
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in the fixed point of 0->1,
 *            1->1001 (A284369); computed by generating the word and recording
 *            the positions of 1
 * Range:     u8 n <= 147, u16 n <= 18272, u32 n <= 18272, u64 n <= 18272,
 *            u128 n <= 18272, big any n
 * Validated: full, pass, 18272 terms through n = 18272 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    static unsigned char *W = NULL;
    static size_t len = 0, cap = 0, rd = 0, scanned = 0;
    static uint64_t *O = NULL;
    static size_t oc = 0, ocap = 0;

    if (W == NULL) {
        cap = 1024;
        W = (unsigned char *)malloc(cap);
        W[0] = 1; W[1] = 0; W[2] = 0; W[3] = 1;
        len = 4; rd = 1; scanned = 0;
        ocap = 256;
        O = (uint64_t *)malloc(ocap * sizeof(uint64_t));
        oc = 0;
    }

    while (oc < (size_t)n) {
        if (scanned < len) {
            if (W[scanned] == 1) {
                if (oc == ocap) {
                    ocap *= 2;
                    O = (uint64_t *)realloc(O, ocap * sizeof(uint64_t));
                }
                O[oc++] = (uint64_t)scanned + 1;
            }
            scanned++;
        } else {
            if (len + 4 > cap) {
                cap *= 2;
                W = (unsigned char *)realloc(W, cap);
            }
            if (W[rd] == 0) {
                W[len++] = 1;
            } else {
                W[len++] = 1; W[len++] = 0; W[len++] = 0; W[len++] = 1;
            }
            rd++;
        }
    }
    return (seq_t)O[n - 1];
}
