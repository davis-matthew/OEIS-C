/*
 * A288259  Positions of 1 in A288257; complement of A288258.
 * https://oeis.org/A288259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A288257, the fixed point of
 *            00->0010, 1->100 starting from 00 (computed by generating the
 *            word)
 * Range:     u8 n <= 67, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A288259_bits = NULL;
static size_t A288259_len = 0;

static void A288259_expand(void)
{
    if (A288259_bits == NULL) {
        A288259_bits = (unsigned char *)calloc(2, 1);
        A288259_len = 2;
        return;
    }
    size_t old_len = A288259_len;
    unsigned char *nb = (unsigned char *)calloc(old_len * 3 + 4, 1);
    size_t nl = 0, i = 0;
    while (i < old_len) {
        if (A288259_bits[i] == 0 && i + 1 < old_len && A288259_bits[i + 1] == 0) {
            nb[nl++] = 0; nb[nl++] = 0; nb[nl++] = 1; nb[nl++] = 0;
            i += 2;
        } else if (A288259_bits[i] == 1) {
            nb[nl++] = 1; nb[nl++] = 0; nb[nl++] = 0;
            i += 1;
        } else {
            nb[nl++] = 0;
            i += 1;
        }
    }
    free(A288259_bits);
    A288259_bits = nb;
    A288259_len = nl;
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n;
    if (A288259_bits == NULL) A288259_expand();
    while (A288259_len < 4 * target + 16) A288259_expand();
    for (;;) {
        size_t count = 0;
        for (size_t i = 0; i < A288259_len; i++) {
            if (A288259_bits[i] == 1) {
                count++;
                if (count == target) return (seq_t)(i + 1);
            }
        }
        A288259_expand();
    }
}
