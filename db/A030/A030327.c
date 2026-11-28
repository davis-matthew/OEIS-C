/*
 * A030327  a(n) is the least k such that the base-2 representation of n
 *          begins at s(k) in A030324.
 * https://oeis.org/A030327
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the binary expansion of n occurs in the
 *            concatenation of binary digits of Fibonacci(2), Fibonacci(3),
 *            ... (A030324) starting at position k; computed by direct search
 *            over a lazily generated bit string
 * Range:     u8 n <= 38, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define FIBW 16384

static uint32_t fib_a[FIBW], fib_b[FIBW];
static uint32_t *fprev = fib_a, *fcur = fib_b;
static size_t lprev = 0, lcur = 0;
static int fib_init = 0;

static unsigned char *bitsbuf = NULL;
static size_t nbits = 0, capbits = 0;

static void extend_bits(void)
{
    size_t i, bl, top;
    uint32_t msw;
    uint64_t carry;
    size_t maxl;

    if (!fib_init) {
        fprev[0] = 1; lprev = 1;
        fcur[0] = 1;  lcur = 1;
        fib_init = 1;
    }
    msw = fcur[lcur - 1];
    top = 0;
    while (top < 32 && (msw >> top) != 0) top++;
    bl = (lcur - 1) * 32 + top;
    if (nbits + bl > capbits) {
        size_t nc = capbits ? capbits * 2 : 4096;
        while (nc < nbits + bl) nc *= 2;
        bitsbuf = (unsigned char *)realloc(bitsbuf, nc);
        capbits = nc;
    }
    for (i = 0; i < bl; i++) {
        size_t pos = bl - 1 - i;
        bitsbuf[nbits + i] = (unsigned char)((fcur[pos >> 5] >> (pos & 31)) & 1);
    }
    nbits += bl;

    /* next = prev + cur, stored into prev array, then swap */
    maxl = lprev > lcur ? lprev : lcur;
    carry = 0;
    for (i = 0; i < maxl; i++) {
        uint64_t x = (i < lprev ? fprev[i] : 0);
        uint64_t y = (i < lcur ? fcur[i] : 0);
        uint64_t s = x + y + carry;
        fprev[i] = (uint32_t)s;
        carry = s >> 32;
    }
    if (carry && maxl < FIBW) { fprev[maxl] = (uint32_t)carry; maxl++; }
    lprev = maxl;
    {
        uint32_t *t = fprev; fprev = fcur; fcur = t;
        size_t tl = lprev; lprev = lcur; lcur = tl;
    }
}

seq_t a(idx_t n)
{
    unsigned char pat[64];
    size_t L = 0, i, j;
    idx_t t = n;
    while (t) { L++; t >>= 1; }
    for (j = 0; j < L; j++) pat[j] = (unsigned char)((n >> (L - 1 - j)) & 1);

    for (i = 0;; i++) {
        while (i + L > nbits) extend_bits();
        if (bitsbuf[i] != pat[0]) continue;
        for (j = 1; j < L; j++)
            if (bitsbuf[i + j] != pat[j]) break;
        if (j == L) return (seq_t)(i + 1);
    }
}
