/*
 * A145734  Indices of palindromes in A033648.
 * https://oeis.org/A145734
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: a(n) = k+1 where k is the n-th index (k>=0) with
 *            A033648(k) a decimal palindrome; A033648(0)=3,
 *            A033648(k+1)=A033648(k)+reverse(A033648(k)) (computed with a
 *            decimal digit array)
 * Range:     u8 n <= 8, u16 n <= 8, u32 n <= 8, u64 n <= 8, u128 n <= 8,
 *            big any n
 * Validated: partial, pass, 8 terms through n = 8 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#define A145734_CAP 12000
#define A145734_MAXT 256

static unsigned A145734_terms[A145734_MAXT];
static int A145734_count = 0;
static bool A145734_done = false;

static void A145734_build(void) {
    size_t cap = (size_t)A145734_CAP + 16;
    unsigned char *d = (unsigned char *)malloc(cap);
    unsigned char *t = (unsigned char *)malloc(cap);
    size_t len = 1;
    if (!d || !t) {
        free(d);
        free(t);
        return;
    }
    d[0] = 3;
    for (unsigned k = 0; k < (unsigned)A145734_CAP; ++k) {
        bool pal = true;
        for (size_t i = 0; i < len / 2; ++i) {
            if (d[i] != d[len - 1 - i]) { pal = false; break; }
        }
        if (pal && A145734_count < A145734_MAXT) {
            A145734_terms[A145734_count++] = k + 1;
        }
        /* x = x + reverse(x) */
        unsigned carry = 0;
        for (size_t i = 0; i < len; ++i) {
            unsigned s = (unsigned)d[i] + (unsigned)d[len - 1 - i] + carry;
            if (s >= 10) { t[i] = (unsigned char)(s - 10); carry = 1; }
            else { t[i] = (unsigned char)s; carry = 0; }
        }
        if (carry) { t[len] = 1; ++len; }
        unsigned char *tmp = d; d = t; t = tmp;
    }
    free(d);
    free(t);
    A145734_done = true;
}

seq_t a(idx_t n) {
    if (!A145734_done) A145734_build();
    if (n >= 1 && n <= (idx_t)A145734_count) {
        return (seq_t)A145734_terms[(size_t)(n - 1)];
    }
    return (seq_t)0;
}
