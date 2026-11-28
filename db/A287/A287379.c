/*
 * A287379  Positions of 0 in A287931; complement of A287380.
 * https://oeis.org/A287379
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A287931, the fixed point of
 *            00->0010, 1->10 starting with 00; computed by generating the
 *            word and scanning
 * Range:     u8 n <= 177, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>

static unsigned char *A287379_buf = NULL;
static size_t A287379_len = 0;

static bool A287379_expand(void) {
    size_t cap = A287379_len * 2 + 10;
    unsigned char *nb = (unsigned char *)malloc(cap);
    size_t i = 0, nl = 0;
    if (!nb) return false;
    while (i < A287379_len) {
        if (A287379_buf[i] == 1) {
            nb[nl++] = 1; nb[nl++] = 0; i++;
        } else if (i + 1 < A287379_len && A287379_buf[i + 1] == 0) {
            nb[nl++] = 0; nb[nl++] = 0; nb[nl++] = 1; nb[nl++] = 0; i += 2;
        } else {
            nb[nl++] = 0; i++;
        }
    }
    free(A287379_buf);
    A287379_buf = nb;
    A287379_len = nl;
    return true;
}

seq_t a(idx_t n) {
    size_t zeros, i;
    if (n == 0) return 0;
    if (A287379_len == 0) {
        A287379_buf = (unsigned char *)malloc(2);
        if (!A287379_buf) return 0;
        A287379_buf[0] = 0; A287379_buf[1] = 0;
        A287379_len = 2;
    }
    for (;;) {
        zeros = 0;
        for (i = 0; i < A287379_len; i++) zeros += (A287379_buf[i] == 0);
        if (zeros >= (size_t)n) break;
        if (!A287379_expand()) return 0;
    }
    zeros = 0;
    for (i = 0; i < A287379_len; i++) {
        if (A287379_buf[i] == 0) {
            zeros++;
            if ((idx_t)zeros == n) return (seq_t)(i + 1);
        }
    }
    return 0;
}
