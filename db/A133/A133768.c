/*
 * A133768  An example of a sequence composed of two twelve tone substitutions
 *          and two binary sequences: c(n)=bn1(n)*a(n)+bn2(n)*b(n) The
 *          resulting sequence is a substitution on 24 tones and zero: 25
 *          tones total.
 * https://oeis.org/A133768
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, uned
 * Formula:   a(n) = bn1(n)*A133270(n) + bn2(n)*A133269(n), where bn1(n) =
 *            A004001(n) mod 2, bn2(n) = A005229(n) mod 2; A004001: h(n) =
 *            h(h(n-1)) + h(n-h(n-1)), h(1) = h(2) = 1; A005229: g(n) =
 *            g(g(n-2)) + g(n-g(n-2)), g(1) = g(2) = 1; A133270: quadruple k
 *            is the minor-7th chord on root A133270(k) (k>1), chord...
 * Range:     u8 n <= 91, u16 n <= 91, u32 n <= 91, u64 n <= 91, u128 n <= 91,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 91 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* tone r (1..12) shifted up by d semitones, wrapped into 1..12 */
static unsigned A133768_shift(unsigned r, unsigned d)
{
    return (r - 1 + d) % 12 + 1;
}

/* j-th tone (0..3) of the minor-7th chord on root r, as tabulated in A133270
   (roots 10..11..12 use a fourth instead of a minor third in that table) */
static unsigned A133768_minor_tone(unsigned r, unsigned j)
{
    unsigned second = (r + 3 <= 12) ? 3u : 5u;
    switch (j) {
        case 0: return r;
        case 1: return A133768_shift(r, second);
        case 2: return A133768_shift(r, 7);
        default: return A133768_shift(r, 10);
    }
}

/* j-th tone (0..3) of the major-7th chord on root r */
static unsigned A133768_major_tone(unsigned r, unsigned j)
{
    switch (j) {
        case 0: return r;
        case 1: return A133768_shift(r, 4);
        case 2: return A133768_shift(r, 7);
        default: return A133768_shift(r, 11);
    }
}

/* A133270(n): quadruple k = ceil(n/4) uses root 1 if k == 1, else A133270(k) */
static unsigned A133768_A133270(uint64_t n)
{
    unsigned j = (unsigned)((n - 1) % 4);
    uint64_t k = (n + 3) / 4;
    unsigned root = (k == 1) ? 1u : A133768_A133270(k);
    return A133768_minor_tone(root, j);
}

/* A133269(n): quadruple k = ceil(n/4) uses root 1 if k == 1, else A133269(k) */
static unsigned A133768_A133269(uint64_t n)
{
    unsigned j = (unsigned)((n - 1) % 4);
    uint64_t k = (n + 3) / 4;
    unsigned root = (k == 1) ? 1u : A133768_A133269(k);
    return A133768_major_tone(root, j);
}

static uint64_t *A133768_H = 0;  /* A004001 */
static uint64_t *A133768_G = 0;  /* A005229 */
static uint64_t A133768_filled = 0;

static void A133768_ensure(uint64_t n)
{
    if (n <= A133768_filled) return;
    uint64_t cap = n;
    if (cap < 2 * A133768_filled) cap = 2 * A133768_filled;
    if (cap < 64) cap = 64;
    uint64_t *h = (uint64_t *)realloc(A133768_H, (size_t)(cap + 1) * sizeof(uint64_t));
    if (!h) abort();
    A133768_H = h;
    uint64_t *g = (uint64_t *)realloc(A133768_G, (size_t)(cap + 1) * sizeof(uint64_t));
    if (!g) abort();
    A133768_G = g;
    if (A133768_filled == 0) {
        A133768_H[0] = 0; A133768_G[0] = 0;
        A133768_H[1] = 1; A133768_H[2] = 1;
        A133768_G[1] = 1; A133768_G[2] = 1;
        A133768_filled = 2;
    }
    for (uint64_t i = A133768_filled + 1; i <= cap; i++) {
        uint64_t p = A133768_H[i - 1];
        A133768_H[i] = A133768_H[p] + A133768_H[i - p];
        uint64_t q = A133768_G[i - 2];
        A133768_G[i] = A133768_G[q] + A133768_G[i - q];
    }
    A133768_filled = cap;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    A133768_ensure((uint64_t)n);
    unsigned b1 = (unsigned)(A133768_H[n] & 1);
    unsigned b2 = (unsigned)(A133768_G[n] & 1);
    unsigned v = 0;
    if (b1) v += A133768_A133270((uint64_t)n);
    if (b2) v += A133768_A133269((uint64_t)n);
    return (seq_t)v;
}
