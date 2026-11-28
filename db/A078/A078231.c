/*
 * A078231  a(n) = A078230(n)/(n^n).
 * https://oeis.org/A078231
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = A078230(n)/n^n, i.e. the least k >= 1 such that the
 *            decimal expansion of k*n^n begins with the digits of n (found by
 *            search, exact decimal big-number arithmetic)
 * Range:     u8 n <= 39, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

seq_t a(idx_t n) {
    uint64_t nn = (uint64_t)n;
    size_t cap = (size_t)((double)nn * log10((double)nn + 1.0)) + 40;
    uint32_t *B = (uint32_t *)malloc(cap * sizeof(uint32_t));
    uint32_t *P = (uint32_t *)malloc(cap * sizeof(uint32_t));
    size_t blen = 1, i;
    uint64_t t, c, k;
    B[0] = 1;
    for (t = 0; t < nn; t++) {
        c = 0;
        for (i = 0; i < blen; i++) {
            uint64_t v = (uint64_t)B[i] * nn + c;
            B[i] = (uint32_t)(v % 10);
            c = v / 10;
        }
        while (c) {
            B[blen++] = (uint32_t)(c % 10);
            c /= 10;
        }
    }
    uint32_t nd[24];
    int L = 0, j;
    {
        uint64_t x = nn;
        while (x) { nd[L++] = (uint32_t)(x % 10); x /= 10; }
    }
    for (k = 1;; k++) {
        size_t plen = blen;
        c = 0;
        for (i = 0; i < blen; i++) {
            uint64_t v = (uint64_t)B[i] * k + c;
            P[i] = (uint32_t)(v % 10);
            c = v / 10;
        }
        while (c) {
            if (plen >= cap) {
                cap *= 2;
                P = (uint32_t *)realloc(P, cap * sizeof(uint32_t));
            }
            P[plen++] = (uint32_t)(c % 10);
            c /= 10;
        }
        if ((int)plen < L) continue;
        int ok = 1;
        for (j = 0; j < L; j++) {
            if (P[plen - 1 - j] != nd[L - 1 - j]) { ok = 0; break; }
        }
        if (ok) break;
    }
    free(B);
    free(P);
    return (seq_t)k;
}
