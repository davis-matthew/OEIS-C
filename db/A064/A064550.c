/*
 * A064550  a(1) = 2, a(n)=a(n-1)+2*Q(n)-n, n > 1 where Q = A005185.
 * https://oeis.org/A064550
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, nice, easy
 * Formula:   a(n) = a(n-1) + 2*Q(n+1) - n, a(0) = 1, where Q = A005185 (a(1)
 *            = 2)
 * Range:     u8 n <= 57, u16 n <= 7175, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A064550_q = NULL;
static idx_t A064550_qlen = 0;

static seq_t A064550_Q(idx_t n) {
    if (n >= A064550_qlen) {
        idx_t newlen = n + 1;
        if (newlen < 2 * A064550_qlen) newlen = 2 * A064550_qlen;
        if (newlen < 8) newlen = 8;
        seq_t *p = mem_new(seq_t, (size_t)newlen);
        if (A064550_q != NULL) {
            mem_copy(p, A064550_q, (size_t)A064550_qlen * sizeof(seq_t));
            mem_free(A064550_q);
        }
        A064550_q = p;
        idx_t i = A064550_qlen;
        if (i < 3) {
            A064550_q[0] = 0;
            A064550_q[1] = 1;
            A064550_q[2] = 1;
            i = 3;
        }
        for (; i < newlen; i++) {
            idx_t i1 = i - (idx_t)A064550_q[i - 1];
            idx_t i2 = i - (idx_t)A064550_q[i - 2];
            A064550_q[i] = A064550_q[i1] + A064550_q[i2];
        }
        A064550_qlen = newlen;
    }
    return A064550_q[n];
}

seq_t a(idx_t n) {
    seq_t s = 1;
    if (n == 0) return s;
    A064550_Q(n + 1);
    for (idx_t k = 1; k <= n; k++) {
        s += (seq_t)2 * A064550_q[k + 1];
        s -= (seq_t)k;
    }
    return s;
}
