/*
 * A087722  Strictly decreasing domain set of A005185.
 * https://oeis.org/A087722
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest value v such that Q(k) = v < Q(k-1) for
 *            some k, where Q = A005185 (Q(1) = Q(2) = 1, Q(k) = Q(k-Q(k-1)) +
 *            Q(k-Q(k-2))). Computed by sieving Q up to N and keeping only
 *            values <= N/8, which later terms of Q (all well above N/8 for k
 *            > N) can no longer produce
 * Range:     u8 n <= 65, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint64_t *A087722_q = NULL;     /* Q[1..A087722_qlen] */
static unsigned char *A087722_seen = NULL; /* seen[v] = 1 if v is a descent value */
static uint64_t A087722_qlen = 0;

static void A087722_extend(uint64_t N) {
    uint64_t *nq = (uint64_t *)malloc((size_t)(N + 1) * sizeof(uint64_t));
    unsigned char *ns = (unsigned char *)calloc((size_t)(N + 1), 1);
    uint64_t i;
    if (A087722_q != NULL) {
        memcpy(nq, A087722_q, (size_t)(A087722_qlen + 1) * sizeof(uint64_t));
        memcpy(ns, A087722_seen, (size_t)(A087722_qlen + 1));
        free(A087722_q);
        free(A087722_seen);
    }
    A087722_q = nq;
    A087722_seen = ns;
    for (i = A087722_qlen + 1; i <= N; i++) {
        if (i <= 2) {
            nq[i] = 1;
        } else {
            nq[i] = nq[i - nq[i - 1]] + nq[i - nq[i - 2]];
        }
        if (i >= 2 && nq[i] < nq[i - 1] && nq[i] <= N) ns[nq[i]] = 1;
    }
    A087722_qlen = N;
}

seq_t a(idx_t n) {
    uint64_t N, limit, v, cnt;
    if (n == 0) return 0;
    if (A087722_qlen < 1024) A087722_extend(1024);
    for (;;) {
        N = A087722_qlen;
        limit = N / 8;
        cnt = 0;
        for (v = 1; v <= limit; v++) {
            if (A087722_seen[v]) {
                cnt++;
                if (cnt == n) return (seq_t)v;
            }
        }
        A087722_extend(N * 2);
    }
}
