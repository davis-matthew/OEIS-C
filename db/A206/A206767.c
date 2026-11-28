/*
 * A206767  Number of 1's in first n terms of A205600.
 * https://oeis.org/A206767
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of 1's among the first n terms of A205600, where
 *            A205600 has b(1)=1, b(2)=2 and for k >= 2 the k-th run is b(k)
 *            copies of [b(1),...,b(k-1)] (computed by direct generation with
 *            a running count)
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A206767_S = NULL;   /* terms of A205600, 1-indexed */
static seq_t *A206767_C = NULL;   /* cumulative count of ones */
static size_t A206767_cap = 0;
static size_t A206767_len = 0;
static size_t A206767_run = 2;

static void A206767_push(seq_t v)
{
    if (A206767_len + 1 > A206767_cap) {
        size_t nc = A206767_cap ? A206767_cap * 2 : 64;
        A206767_S = mem_resize(seq_t, A206767_S, nc + 1);
        A206767_C = mem_resize(seq_t, A206767_C, nc + 1);
        A206767_cap = nc;
    }
    A206767_len++;
    A206767_S[A206767_len] = v;
    seq_t prev = (A206767_len > 1) ? A206767_C[A206767_len - 1] : (seq_t)0;
    A206767_C[A206767_len] = prev + ((v == 1) ? 1 : 0);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A206767_len == 0) {
        A206767_push(1);
        A206767_push(2);
        A206767_run = 2;
    }
    size_t target = (size_t)n;
    while (A206767_len < target) {
        long long k = (long long)A206767_S[A206767_run];
        for (long long c = 0; c < k; ++c) {
            for (size_t i = 1; i < A206767_run; ++i) {
                seq_t v = A206767_S[i];
                A206767_push(v);
            }
        }
        A206767_run++;
    }
    return A206767_C[target];
}
