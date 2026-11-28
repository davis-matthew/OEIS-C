/*
 * A022304  Index of n-th 1 in A022303.
 * https://oeis.org/A022304
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the (n+1)-th 1 in A022303 (1-based
 *            positions); computed by generating A022303
 *            (a(1)=1,a(2)=2,a(3)=1, run k has length a(k-2), values alternate
 *            1,2)
 * Range:     u8 n <= 61, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static unsigned char *A022303_s = NULL;
static idx_t A022303_len = 0, A022303_cap = 0;
static idx_t *A022304_ones = NULL;
static idx_t A022304_cnt = 0, A022304_ocap = 0;
static idx_t A022303_run = 0, A022303_rem = 0;
static unsigned char A022303_val = 0;

static void A022304_push(unsigned char v)
{
    if (A022303_len == A022303_cap) {
        A022303_cap = A022303_cap ? A022303_cap * 2 : 1024;
        A022303_s = (unsigned char *)realloc(A022303_s, (size_t)A022303_cap);
    }
    A022303_s[A022303_len++] = v;
    if (v == 1) {
        if (A022304_cnt == A022304_ocap) {
            A022304_ocap = A022304_ocap ? A022304_ocap * 2 : 1024;
            A022304_ones = (idx_t *)realloc(A022304_ones, (size_t)A022304_ocap * sizeof(idx_t));
        }
        A022304_ones[A022304_cnt++] = A022303_len; /* 1-based position */
    }
}

seq_t a(idx_t n)
{
    if (A022303_s == NULL) {
        A022304_push(1);
        A022304_push(2);
        A022304_push(1);
        A022303_run = 4;
        A022303_val = 2;
        A022303_rem = A022303_s[1];
    }
    while (A022304_cnt <= n) {
        A022304_push(A022303_val);
        if (--A022303_rem == 0) {
            ++A022303_run;
            A022303_val = (A022303_run & 1) ? 1 : 2;
            A022303_rem = A022303_s[A022303_run - 3];
        }
    }
    return (seq_t)A022304_ones[n];
}
