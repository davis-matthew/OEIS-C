/*
 * A088781  A068164 indexed by A000040.
 * https://oeis.org/A088781
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = k such that A068164(n) = A000040(k), where A068164(n) is
 *            the smallest prime whose decimal digits contain the digits of n
 *            as a subsequence (n with zero or more digits inserted); found by
 *            sieving primes in order and counting them until the first match
 * Range:     u8 n <= 61, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* digits of n appear, in order, among the digits of p */
static int A088781_contains(uint64_t p, const char *pat, int pl)
{
    char buf[24];
    int len = 0, i, j;
    if (p == 0)
        buf[len++] = '0';
    while (p > 0) {
        buf[len++] = (char)('0' + (int)(p % 10));
        p /= 10;
    }
    /* buf is reversed: scan from the most significant digit */
    j = 0;
    for (i = len - 1; i >= 0 && j < pl; i--)
        if (buf[i] == pat[j])
            j++;
    return j == pl;
}

seq_t a(idx_t n)
{
    char pat[24];
    int pl = 0;
    uint64_t t = (uint64_t)n;
    uint64_t lim = 1024;
    if (n < 1)
        return (seq_t)0;
    {
        char tmp[24];
        int k = 0;
        while (t > 0) {
            tmp[k++] = (char)('0' + (int)(t % 10));
            t /= 10;
        }
        while (k > 0)
            pat[pl++] = tmp[--k];
    }
    for (;;) {
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j, idx = 0;
        if (!comp)
            return (seq_t)0;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                idx++;
                if (A088781_contains(i, pat, pl)) {
                    free(comp);
                    return (seq_t)idx;
                }
            }
        }
        free(comp);
        lim *= 4;
    }
}
