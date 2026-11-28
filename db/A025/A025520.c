/*
 * A025520  Least k>1 such that reverse of first n terms of A022303 repeats
 *          beginning at k-th term.
 * https://oeis.org/A025520
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>1 such that A022303(k+i-1) = A022303(n-i+1) for
 *            i=1..n (search over generated A022303 terms)
 * Range:     u8 n <= 21, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A022303_s = NULL;
static size_t A022303_len = 0;
static size_t A022303_cap = 0;
static size_t A022303_run = 4; /* next run index (1-based) to emit */

static void A022303_push(unsigned char v)
{
    if (A022303_len == A022303_cap) {
        size_t nc = A022303_cap ? A022303_cap * 2 : 256;
        unsigned char *t = (unsigned char *)realloc(A022303_s, nc);
        A022303_s = t;
        A022303_cap = nc;
    }
    A022303_s[A022303_len++] = v;
}

static void A022303_ensure(size_t L)
{
    if (A022303_len == 0) {
        A022303_push(1);
        A022303_push(2);
        A022303_push(1);
    }
    while (A022303_len < L) {
        unsigned char val = (A022303_run & 1) ? 1 : 2;
        size_t cnt = A022303_s[A022303_run - 3];
        size_t j;
        for (j = 0; j < cnt; j++)
            A022303_push(val);
        A022303_run++;
    }
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    size_t k;
    if (m == 0)
        return (seq_t)0;
    A022303_ensure(m + 8);
    for (k = 2;; k++) {
        size_t i;
        int ok = 1;
        A022303_ensure(k + m + 1);
        for (i = 0; i < m; i++) {
            if (A022303_s[k - 1 + i] != A022303_s[m - 1 - i]) {
                ok = 0;
                break;
            }
        }
        if (ok)
            return (seq_t)k;
    }
}
