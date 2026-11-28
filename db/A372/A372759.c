/*
 * A372759  6th prepended column of the 3-Zeckendorf array (A136189).
 * https://oeis.org/A372759
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = H(H(H(n-2))) for n >= 3, a(1) = a(2) = 0, where H(m) = m
 *            - H(H(H(m-1))), H(0) = 0 (A005374); this is
 *            A005374(A372758(n-1)-1) with A372758(m) = H(H(m-1)) + 1
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A372759_H = NULL;
static idx_t A372759_cap = 0;
static idx_t A372759_len = 0;

static void A372759_ensure(idx_t m) {
    if (A372759_H == NULL || m >= A372759_cap) {
        idx_t nc = m + 1024;
        seq_t *nm = mem_new(seq_t, nc);
        if (A372759_H != NULL) {
            for (idx_t i = 0; i < A372759_len; i++) nm[i] = A372759_H[i];
            mem_free(A372759_H);
        }
        A372759_H = nm;
        A372759_cap = nc;
    }
    if (A372759_len == 0) {
        A372759_H[0] = (seq_t)0;
        A372759_len = 1;
    }
    for (idx_t i = A372759_len; i <= m; i++) {
        long long p = (long long)A372759_H[i - 1];
        long long q = (long long)A372759_H[p];
        A372759_H[i] = (seq_t)i - A372759_H[q];
    }
    if (m + 1 > A372759_len) A372759_len = m + 1;
}

seq_t a(idx_t n) {
    if (n < 3) return (seq_t)0;
    A372759_ensure(n);
    long long m = (long long)(n - 2);
    long long h1 = (long long)A372759_H[m];
    long long h2 = (long long)A372759_H[h1];
    return A372759_H[h2];
}
