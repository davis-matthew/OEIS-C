/*
 * A317161  Let b(1) = b(2) = 1; for n >= 3, b(n) = n - b(t(n)) - b(n-t(n))
 *          where t = A005185. a(n) = 2*b(n) - n.
 * https://oeis.org/A317161
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, look
 * Formula:   b(1) = b(2) = 1; b(n) = n - b(t(n)) - b(n-t(n)) for n >= 3,
 *            where t = A005185 (t(1) = t(2) = 1, t(n) = t(n-t(n-1)) +
 *            t(n-t(n-2))); a(n) = 2*b(n) - n
 * Range:     i8 n <= 191, i16 n <= 24064, i32 n <= 24064, i64 n <= 24064,
 *            i128 n <= 24064, big any n
 * Validated: full, pass, 24064 terms through n = 24064 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A317161_Q = NULL;
static seq_t *A317161_B = NULL;
static idx_t A317161_cap = 0;   /* allocated size */
static idx_t A317161_done = 0;  /* values computed for indices 1..done */

static void A317161_grow(idx_t newcap) {
    seq_t *q = mem_new(seq_t, (size_t)newcap);
    seq_t *b = mem_new(seq_t, (size_t)newcap);
    if (A317161_Q != NULL) {
        mem_copy(q, A317161_Q, (size_t)A317161_cap * sizeof(seq_t));
        mem_copy(b, A317161_B, (size_t)A317161_cap * sizeof(seq_t));
        mem_free(A317161_Q);
        mem_free(A317161_B);
    }
    A317161_Q = q;
    A317161_B = b;
    A317161_cap = newcap;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (n >= A317161_cap) {
        idx_t nc = n + 1;
        if (nc < 2 * A317161_cap) nc = 2 * A317161_cap;
        if (nc < 16) nc = 16;
        A317161_grow(nc);
    }
    while (A317161_done < n) {
        idx_t i = A317161_done + 1;
        if (i <= 2) {
            A317161_Q[i] = 1;
            A317161_B[i] = 1;
        } else {
            idx_t i1 = i - (idx_t)(long long)A317161_Q[i - 1];
            idx_t i2 = i - (idx_t)(long long)A317161_Q[i - 2];
            A317161_Q[i] = A317161_Q[i1] + A317161_Q[i2];
            idx_t t = (idx_t)(long long)A317161_Q[i];
            A317161_B[i] = (seq_t)i - A317161_B[t] - A317161_B[i - t];
        }
        A317161_done = i;
    }
    return 2 * A317161_B[n] - (seq_t)n;
}
