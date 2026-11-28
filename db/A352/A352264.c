/*
 * A352264  Integers that need 6 iterations of the map x->A352172(x) to reach
 *          1.
 * https://oeis.org/A352264
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: k is a term iff iterating x -> A352172(x) = (product of
 *            nonzero digits of x)^3 starting from k first reaches 1 after
 *            exactly 6 steps; chain computed in exact decimal bignums
 * Range:     u8 none, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

#define A352264_BASE 1000000000u

static uint32_t *A352264_bufA = 0, *A352264_bufB = 0;
static size_t A352264_capA = 0, A352264_capB = 0;

static void A352264_ensure(uint32_t **buf, size_t *cap, size_t need) {
    if (*cap < need) {
        size_t nc = *cap ? *cap : 64;
        while (nc < need) nc *= 2;
        *buf = (uint32_t *)realloc(*buf, nc * sizeof(uint32_t));
        *cap = nc;
    }
}

/* x (base 1e9 limbs, little endian) *= m, m < 2^32 */
static void A352264_mul_small(uint32_t *x, size_t *len, uint32_t m) {
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < *len; i++) {
        uint64_t t = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)(t % A352264_BASE);
        carry = t / A352264_BASE;
    }
    while (carry) {
        x[(*len)++] = (uint32_t)(carry % A352264_BASE);
        carry /= A352264_BASE;
    }
}

/* B = product of cubes of nonzero decimal digits of A */
static void A352264_step(const uint32_t *A, size_t lenA, uint32_t *B, size_t *lenB) {
    size_t i;
    uint32_t acc = 1;
    B[0] = 1;
    *lenB = 1;
    for (i = 0; i < lenA; i++) {
        uint32_t limb = A[i];
        int j;
        for (j = 0; j < 9 && limb; j++) {
            uint32_t d = limb % 10;
            limb /= 10;
            if (d > 1) {
                uint32_t c = d * d * d;
                if ((uint64_t)acc * c >= 4000000u) {
                    A352264_mul_small(B, lenB, acc);
                    acc = 1;
                }
                acc *= c;
            }
        }
    }
    if (acc > 1) A352264_mul_small(B, lenB, acc);
}

static bool A352264_needs_six(idx_t k) {
    size_t lenA = 0, lenB, step;
    uint64_t v = (uint64_t)k;
    A352264_ensure(&A352264_bufA, &A352264_capA, 4);
    do {
        A352264_bufA[lenA++] = (uint32_t)(v % A352264_BASE);
        v /= A352264_BASE;
    } while (v);
    for (step = 0; step < 6; step++) {
        uint32_t *tmp;
        size_t tcap;
        if (lenA == 1 && A352264_bufA[0] == 1) return false; /* reached 1 too early */
        A352264_ensure(&A352264_bufB, &A352264_capB, 3 * lenA + 4);
        A352264_step(A352264_bufA, lenA, A352264_bufB, &lenB);
        tmp = A352264_bufA; A352264_bufA = A352264_bufB; A352264_bufB = tmp;
        tcap = A352264_capA; A352264_capA = A352264_capB; A352264_capB = tcap;
        lenA = lenB;
    }
    return lenA == 1 && A352264_bufA[0] == 1;
}

seq_t a(idx_t n) {
    static idx_t *terms = 0;
    static size_t cnt = 0, cap = 0;
    static idx_t next_k = 1;
    while (cnt < (size_t)n) {
        idx_t k = next_k++;
        if (A352264_needs_six(k)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (idx_t *)realloc(terms, cap * sizeof(idx_t));
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[n - 1];
}
