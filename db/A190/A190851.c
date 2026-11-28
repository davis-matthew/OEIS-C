/*
 * A190851  Integers in (A190808)/2; contains A190808 as a proper subsequence.
 * https://oeis.org/A190851
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n-th even term of A190808)/2, where A190808 is generated
 *            by a(1)=1 and x in A => 2x, 3x+1 in A (two-queue merge,
 *            increasing order)
 * Range:     u8 n <= 40, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A190851_A = NULL;
static size_t A190851_len = 0, A190851_cap = 0;
static size_t A190851_i2 = 0, A190851_j3 = 0;
static seq_t *A190851_E = NULL;
static size_t A190851_elen = 0, A190851_ecap = 0;

static void A190851_pushA(seq_t v)
{
    if (A190851_len >= A190851_cap) {
        size_t nc = A190851_cap ? A190851_cap * 2 : 1024;
        if (A190851_A == NULL) {
            A190851_A = mem_new(seq_t, nc);
        } else {
            A190851_A = mem_resize(seq_t, A190851_A, nc);
        }
        A190851_cap = nc;
    }
    A190851_A[A190851_len++] = v;
}

static void A190851_pushE(seq_t v)
{
    if (A190851_elen >= A190851_ecap) {
        size_t nc = A190851_ecap ? A190851_ecap * 2 : 1024;
        if (A190851_E == NULL) {
            A190851_E = mem_new(seq_t, nc);
        } else {
            A190851_E = mem_resize(seq_t, A190851_E, nc);
        }
        A190851_ecap = nc;
    }
    A190851_E[A190851_elen++] = v;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A190851_len == 0) {
        A190851_pushA((seq_t)1);
    }
    while (A190851_elen < (size_t)n) {
        seq_t c2 = A190851_A[A190851_i2] * 2;
        seq_t c3 = A190851_A[A190851_j3] * 3 + 1;
        seq_t nx = (c2 < c3) ? c2 : c3;
        if (c2 == nx) A190851_i2++;
        if (c3 == nx) A190851_j3++;
        A190851_pushA(nx);
        if ((nx & 1) == 0) {
            A190851_pushE(nx / 2);
        }
    }
    return A190851_E[(size_t)(n - 1)];
}
