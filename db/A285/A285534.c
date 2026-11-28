/*
 * A285534  Positions of 0 in A285533; complement of A285535.
 * https://oeis.org/A285534
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285533, the fixed point of 1
 *            -> 1101001111, 0 -> 01000100 (the square of the morphism 0->11,
 *            1->0100); computed by expanding the word and scanning
 * Range:     u8 n <= 119, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static unsigned char *A285534_w = NULL;
static size_t A285534_len = 0;
static size_t A285534_zeros = 0;

static const unsigned char A285534_B1[10] = {1,1,0,1,0,0,1,1,1,1};
static const unsigned char A285534_B0[8]  = {0,1,0,0,0,1,0,0};

static void A285534_expand(void)
{
    if (A285534_w == NULL) {
        A285534_w = (unsigned char *)malloc(1);
        if (!A285534_w) abort();
        A285534_w[0] = 1;
        A285534_len = 1;
        A285534_zeros = 0;
        return;
    }
    size_t nl = 0;
    for (size_t i = 0; i < A285534_len; i++)
        nl += A285534_w[i] ? 10 : 8;
    unsigned char *t = (unsigned char *)malloc(nl);
    if (!t) abort();
    size_t p = 0, z = 0;
    for (size_t i = 0; i < A285534_len; i++) {
        if (A285534_w[i]) {
            for (int k = 0; k < 10; k++) { t[p] = A285534_B1[k]; if (!t[p]) z++; p++; }
        } else {
            for (int k = 0; k < 8; k++) { t[p] = A285534_B0[k]; if (!t[p]) z++; p++; }
        }
    }
    free(A285534_w);
    A285534_w = t;
    A285534_len = nl;
    A285534_zeros = z;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (A285534_w == NULL) A285534_expand();
    while ((uint64_t)A285534_zeros < (uint64_t)n) A285534_expand();
    uint64_t cnt = 0;
    for (size_t i = 0; i < A285534_len; i++) {
        if (A285534_w[i] == 0) {
            cnt++;
            if (cnt == (uint64_t)n) return (seq_t)(i + 1);
        }
    }
    return 0;
}
