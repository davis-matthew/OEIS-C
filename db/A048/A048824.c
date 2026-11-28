/*
 * A048824  a(n) = least k such that A048823(n) = k.
 * https://oeis.org/A048824
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A048823(k) = n, where A048823(2)=0 and
 *            A048823(m) = min{ A048823(m-1)+1, A048823(m/d) : 2<=d<=sqrt(m),
 *            d|m }; computed by a forward sieve over growing limits
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint64_t A048824_first[256];
static uint64_t A048824_limit = 0;

static void A048824_build(uint64_t L)
{
    unsigned char *c = (unsigned char *)malloc((size_t)L + 1);
    uint64_t i, d;
    int k;
    if (!c) return;
    for (i = 0; i <= L; i++) c[i] = 255;
    for (k = 0; k < 256; k++) A048824_first[k] = 0;
    c[2] = 0;
    {
        unsigned char prev = 0;
        for (i = 2; i <= L; i++) {
            unsigned char v = c[i];
            if (i > 2) {
                unsigned char b = (unsigned char)(prev + 1);
                if (b < v) v = b;
            }
            if (v < 255 && A048824_first[v] == 0) A048824_first[v] = i;
            prev = v;
            for (d = 2; d <= i && i * d <= L; d++) {
                if (c[i * d] > v) c[i * d] = v;
            }
        }
    }
    free(c);
    A048824_limit = L;
}

seq_t a(idx_t n)
{
    if (n >= 250) return (seq_t)0;
    if (A048824_limit == 0) A048824_build(4096);
    while (A048824_first[n] == 0 && A048824_limit < 700000000ULL)
        A048824_build(A048824_limit * 4);
    return (seq_t)A048824_first[n];
}
