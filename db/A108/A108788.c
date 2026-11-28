/*
 * A108788  First difference of binary numbers in A108787.
 * https://oeis.org/A108788
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = n-th bit of the concatenation of binary expansions of
 *            b(1), b(2), ...; where b(1)=1, b(k+1)=b(k)+a(k) (A108787 binary
 *            terms)
 * Range:     u8 n <= 100, u16 n <= 100, u32 n <= 100, u64 n <= 100,
 *            u128 n <= 100, big any n
 * Validated: partial, pass, 100 terms through n = 100 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static char *bits = NULL;
    static size_t bits_cap = 0, bits_len = 0, bits_pos = 0;
    static seq_t cur = 1;

    if (n == 0) return (seq_t)0;

    if (bits == NULL) {
        bits_cap = 64;
        bits = (char *)malloc(bits_cap);
        if (!bits) abort();
        bits[0] = 1;
        bits_len = 1;
        bits_pos = 0;
        cur = 1;
    }

    while ((idx_t)bits_len < n) {
        cur = cur + (seq_t)(int)bits[bits_pos];
        bits_pos++;

        int nb = 0;
        seq_t t = cur;
        while (t != 0) { t >>= 1; nb++; }
        if (nb == 0) nb = 1;

        if (bits_len + (size_t)nb > bits_cap) {
            size_t nc = bits_cap * 2;
            while (nc < bits_len + (size_t)nb) nc *= 2;
            char *p = (char *)realloc(bits, nc);
            if (!p) abort();
            bits = p;
            bits_cap = nc;
        }
        for (int i = nb; i > 0; --i) {
            seq_t bit = (cur >> (i - 1)) & 1;
            bits[bits_len++] = (bit != 0) ? 1 : 0;
        }
    }

    return (seq_t)(int)bits[n - 1];
}
