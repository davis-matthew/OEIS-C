/*
 * A031323  Least k such that base 10 representation of n begins at s(k),
 *          where s=A031312.
 * https://oeis.org/A031323
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the decimal digits of n appear in the
 *            string of concatenated odd numbers (A031312) starting at
 *            position k; found by scanning a lazily extended digit stream
 * Range:     u8 n <= 21, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static unsigned char *A031323_buf = 0;
static size_t A031323_len = 0;
static size_t A031323_cap = 0;
static uint64_t A031323_next = 1;

static void A031323_extend(void)
{
    unsigned char tmp[24];
    int c = 0;
    uint64_t v = A031323_next;
    while (v) {
        tmp[c++] = (unsigned char)(v % 10);
        v /= 10;
    }
    if (A031323_len + (size_t)c > A031323_cap) {
        size_t nc = A031323_cap ? A031323_cap * 2 : 4096;
        unsigned char *p = (unsigned char *)realloc(A031323_buf, nc);
        if (!p) abort();
        A031323_buf = p;
        A031323_cap = nc;
    }
    while (c > 0) {
        A031323_buf[A031323_len++] = tmp[--c];
    }
    A031323_next += 2;
}

seq_t a(idx_t n)
{
    unsigned char pat[24];
    unsigned char rev[24];
    int L = 0;
    uint64_t v = (uint64_t)n;
    while (v) {
        rev[L++] = (unsigned char)(v % 10);
        v /= 10;
    }
    if (L == 0) {
        rev[0] = 0;
        L = 1;
    }
    for (int i = 0; i < L; i++) pat[i] = rev[L - 1 - i];

    size_t start = 0;
    for (;;) {
        while (A031323_len < start + (size_t)L) A031323_extend();
        const unsigned char *s = A031323_buf + start;
        int ok = 1;
        for (int i = 0; i < L; i++) {
            if (s[i] != pat[i]) { ok = 0; break; }
        }
        if (ok) return (seq_t)(start + 1);
        start++;
    }
}
