/*
 * A191169  Integers in (A191122)/4; contains A191122 as a proper subsequence.
 * https://oeis.org/A191169
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th term of {y/4 : y in A191122, 4 | y}; computed by
 *            merge-generating A191122 (a(1)=1; x in A -> 3x-1, 4x in A)
 * Range:     u8 n <= 18, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191169_L = NULL;
static size_t A191169_Ln = 0, A191169_Lcap = 0;
static seq_t *A191169_M = NULL;
static size_t A191169_Mn = 0, A191169_Mcap = 0;
static size_t A191169_i3 = 0, A191169_i4 = 0;

static void A191169_pushL(seq_t v) {
    if (A191169_Ln == A191169_Lcap) {
        size_t nc = A191169_Lcap ? A191169_Lcap * 2 : 64;
        seq_t *p = mem_resize(seq_t, A191169_L, nc);
        if (!p) abort();
        A191169_L = p;
        A191169_Lcap = nc;
    }
    A191169_L[A191169_Ln++] = v;
    if (v % 4 == 0) {
        if (A191169_Mn == A191169_Mcap) {
            size_t nc = A191169_Mcap ? A191169_Mcap * 2 : 64;
            seq_t *p = mem_resize(seq_t, A191169_M, nc);
            if (!p) abort();
            A191169_M = p;
            A191169_Mcap = nc;
        }
        A191169_M[A191169_Mn++] = v / 4;
    }
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (A191169_Ln == 0) A191169_pushL((seq_t)1);
    while ((idx_t)A191169_Mn < n) {
        seq_t a3 = (seq_t)3 * A191169_L[A191169_i3] - (seq_t)1;
        seq_t a4 = (seq_t)4 * A191169_L[A191169_i4];
        seq_t v = a3 < a4 ? a3 : a4;
        if (a3 == v) A191169_i3++;
        if (a4 == v) A191169_i4++;
        A191169_pushL(v);
    }
    return A191169_M[(size_t)(n - 1)];
}
