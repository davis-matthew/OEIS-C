/*
 * A332873  Number of non-unimodal, non-co-unimodal sequences of length n
 *          covering an initial interval of positive integers.
 * https://oeis.org/A332873
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000670(n) + A000225(n) - 2*A007052(n-1) for n > 0; a(0)
 *            = 0
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 11, u64 n <= 18, u128 n <= 30,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A000670_a(idx_t n) {
    seq_t *A = mem_new(seq_t, n + 1);
    seq_t *C = mem_new(seq_t, n + 1);
    idx_t i, k;
    seq_t r;
    A[0] = 1;
    C[0] = 1;
    for (i = 1; i <= n; i++) {
        seq_t s = 0;
        C[i] = 0;
        for (k = i; k >= 1; k--) C[k] += C[k - 1];
        for (k = 1; k <= i; k++) s += C[k] * A[i - k];
        A[i] = s;
    }
    r = A[n];
    mem_free(A);
    mem_free(C);
    return r;
}

static seq_t A000225_a(idx_t n) {
    seq_t r = 0;
    idx_t i;
    for (i = 0; i < n; i++) r = r * 2 + 1;
    return r;
}

static seq_t A007052_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)3;
    seq_t prev2 = (seq_t)1;
    seq_t prev1 = (seq_t)3;
    for (idx_t i = 2; i <= n; i++) {
        seq_t curr = (seq_t)4 * prev1 - (seq_t)2 * prev2;
        prev2 = prev1;
        prev1 = curr;
    }
    return prev1;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    seq_t s = A000670_a(n) + A000225_a(n);
    return s - (seq_t)2 * A007052_a(n - 1);
}
