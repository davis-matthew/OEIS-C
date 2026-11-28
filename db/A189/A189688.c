/*
 * A189688  Partial sums of A189687.
 * https://oeis.org/A189688
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A189687(k), where A189687 is the fixed point
 *            of the morphism 0->011, 1->01 starting from 0
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static unsigned char *A189688_w = NULL;
static uint64_t *A189688_ps = NULL;
static size_t A189688_len = 0;

static void A189688_extend(size_t n)
{
    if (A189688_w == NULL) {
        A189688_w = (unsigned char *)malloc(1);
        if (!A189688_w) exit(1);
        A189688_w[0] = 0;
        A189688_len = 1;
    }
    int grown = 0;
    while (A189688_len < n) {
        size_t old = A189688_len;
        unsigned char *nb = (unsigned char *)malloc(old * 3);
        if (!nb) exit(1);
        size_t pos = 0;
        for (size_t i = 0; i < old; ++i) {
            nb[pos++] = 0;
            nb[pos++] = 1;
            if (A189688_w[i] == 0) nb[pos++] = 1;
        }
        free(A189688_w);
        A189688_w = nb;
        A189688_len = pos;
        grown = 1;
    }
    if (grown || A189688_ps == NULL) {
        free(A189688_ps);
        A189688_ps = (uint64_t *)malloc(A189688_len * sizeof(uint64_t));
        if (!A189688_ps) exit(1);
        uint64_t s = 0;
        for (size_t i = 0; i < A189688_len; ++i) {
            s += A189688_w[i];
            A189688_ps[i] = s;
        }
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A189688_ps == NULL || (idx_t)A189688_len < n)
        A189688_extend((size_t)n);
    return (seq_t)A189688_ps[(size_t)(n - 1)];
}
