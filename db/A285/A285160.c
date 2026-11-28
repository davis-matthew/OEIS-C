/*
 * A285160  Positions of 0 in A285159; complement of A285161.
 * https://oeis.org/A285160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285159, the 0-limiting word of
 *            the morphism 0->10, 1->0011 (built by iterating the morphism and
 *            scanning)
 * Range:     u8 n <= 128, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

static uint8_t *A285160_w = NULL;
static size_t A285160_len = 0;
static size_t A285160_zeros = 0;

static void A285160_step(void)
{
    size_t nl = 0;
    for (size_t i = 0; i < A285160_len; ++i)
        nl += A285160_w[i] ? 4 : 2;
    uint8_t *nw = (uint8_t *)malloc(nl);
    size_t p = 0, zeros = 0;
    for (size_t i = 0; i < A285160_len; ++i) {
        if (A285160_w[i] == 0) {
            nw[p++] = 1; nw[p++] = 0;
            zeros += 1;
        } else {
            nw[p++] = 0; nw[p++] = 0; nw[p++] = 1; nw[p++] = 1;
            zeros += 2;
        }
    }
    free(A285160_w);
    A285160_w = nw;
    A285160_len = nl;
    A285160_zeros = zeros;
}

seq_t a(idx_t n)
{
    if (n < 1u)
        return (seq_t)0;
    if (A285160_w == NULL) {
        A285160_w = (uint8_t *)malloc(1);
        A285160_w[0] = 0;
        A285160_len = 1;
        A285160_zeros = 1;
    }
    while ((idx_t)A285160_zeros < n) {
        A285160_step();
        A285160_step();   /* even iterations are prefixes of the limit word */
    }
    idx_t cnt = 0;
    for (size_t i = 0; i < A285160_len; ++i) {
        if (A285160_w[i] == 0) {
            ++cnt;
            if (cnt == n)
                return (seq_t)(i + 1);
        }
    }
    return (seq_t)0;
}
