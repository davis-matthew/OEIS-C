/*
 * A031259  a(n)=least k such that base 5 representation of n begins at s(k),
 *          where s=A031253.
 * https://oeis.org/A031259
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-5 digits of n occur in the
 *            digit stream s = A031253 (concatenated base-5 odd numbers)
 *            starting at position k; found by search
 * Range:     u8 n <= 41, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static unsigned char *A031259_buf = 0;
static size_t A031259_len = 0, A031259_cap = 0;
static uint64_t A031259_next_odd = 1;

static void A031259_extend(void)
{
    unsigned char d[40];
    int l = 0;
    uint64_t t = A031259_next_odd;
    do { d[l++] = (unsigned char)(t % 5); t /= 5; } while (t);
    A031259_next_odd += 2;
    if (A031259_len + (size_t)l > A031259_cap) {
        size_t nc = A031259_cap ? A031259_cap * 2 : 4096;
        unsigned char *nb = (unsigned char *)realloc(A031259_buf, nc);
        if (!nb) abort();
        A031259_buf = nb;
        A031259_cap = nc;
    }
    while (l > 0) A031259_buf[A031259_len++] = d[--l];
}

seq_t a(idx_t n)
{
    unsigned char p[40];
    size_t L = 0;
    uint64_t t = (uint64_t)n;
    unsigned char rev[40];
    do { rev[L++] = (unsigned char)(t % 5); t /= 5; } while (t);
    for (size_t i = 0; i < L; i++) p[i] = rev[L - 1 - i];

    size_t pos = 0;
    for (;;) {
        while (pos + L > A031259_len) A031259_extend();
        if (A031259_buf[pos] == p[0] && memcmp(A031259_buf + pos, p, L) == 0)
            return (seq_t)(pos + 1);
        pos++;
    }
}
