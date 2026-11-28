/*
 * A025521  Least k>1 such that complement of first n terms of A022303 repeats
 *          beginning at k-th term.
 * https://oeis.org/A025521
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k>1 such that A022303(k+i-1) = 3 - A022303(i) for
 *            i=1..n; found by direct search over a generated prefix of
 *            A022303 (Kolakoski-type sequence of 1's and 2's)
 * Range:     u8 n <= 39, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A025521_s = NULL;
static uint64_t A025521_len = 0;
static uint64_t A025521_cap = 0;
static uint64_t A025521_run_idx = 0;
static uint64_t A025521_rem = 0;
static unsigned char A025521_val = 0;

static void A025521_ensure(uint64_t need)
{
    if (A025521_s == NULL) {
        A025521_cap = 1024;
        A025521_s = (unsigned char *)malloc((size_t)A025521_cap);
        A025521_s[0] = 1;
        A025521_s[1] = 2;
        A025521_s[2] = 1;
        A025521_len = 3;
        A025521_run_idx = 4;
        A025521_val = 2;
        A025521_rem = A025521_s[1];
    }
    if (need > A025521_cap) {
        uint64_t nc = A025521_cap;
        while (nc < need) nc *= 2;
        A025521_s = (unsigned char *)realloc(A025521_s, (size_t)nc);
        A025521_cap = nc;
    }
    while (A025521_len < need) {
        A025521_s[A025521_len++] = A025521_val;
        if (--A025521_rem == 0) {
            A025521_run_idx++;
            A025521_val = (A025521_run_idx & 1) ? 1 : 2;
            A025521_rem = A025521_s[A025521_run_idx - 3];
        }
    }
}

seq_t a(idx_t n)
{
    uint64_t nn = (uint64_t)n;
    uint64_t k, i;
    if (nn == 0) return (seq_t)0;
    A025521_ensure(nn + 2);
    for (k = 2;; k++) {
        A025521_ensure(k + nn - 1 + 1);
        for (i = 0; i < nn; i++) {
            if (A025521_s[k - 1 + i] != 3 - A025521_s[i]) break;
        }
        if (i == nn) return (seq_t)k;
    }
}
