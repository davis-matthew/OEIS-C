/*
 * A340529  Irregular triangle read by rows T(n,k), (n >= 1, k >= 1), in which
 *          row n has length A000041(n-1) and every column k is A006218.
 * https://oeis.org/A340529
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = A006218(A336811(n,k)), where A336811(n,k) = 1 + n -
 *            s(k), s(k) = least s with A000041(s-1) >= k; row n has length
 *            A000041(n-1)
 * Range:     u8 n <= 97, u16 n <= 97, u32 n <= 97, u64 n <= 97, u128 n <= 97,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 97 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *tp_P = 0;
static idx_t tp_len = 0;

/* SHARED_HELPER: partition numbers p(0..N) via Euler pentagonal recurrence, cached */
static void tp_ensure(idx_t N) {
    if (N < tp_len) return;
    idx_t newlen = N + 1;
    if (newlen < 2 * tp_len) newlen = 2 * tp_len;
    if (newlen < 16) newlen = 16;
    seq_t *q = mem_new(seq_t, (size_t)newlen);
    for (idx_t i = 0; i < tp_len; i++) q[i] = tp_P[i];
    if (tp_P) mem_free(tp_P);
    tp_P = q;
    idx_t start = tp_len;
    tp_len = newlen;
    for (idx_t i = start; i < tp_len; i++) {
        if (i == 0) { tp_P[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += tp_P[i - g1];
                if (g2 <= i) pos += tp_P[i - g2];
            } else {
                neg += tp_P[i - g1];
                if (g2 <= i) neg += tp_P[i - g2];
            }
        }
        tp_P[i] = pos - neg;
    }
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    seq_t target = (seq_t)n;
    seq_t cum = 0;
    idx_t r = 1;
    for (;;) {
        tp_ensure(r - 1);
        seq_t len = tp_P[r - 1];
        if (cum + len < target) {
            cum += len;
            r++;
        } else break;
    }
    seq_t k = target - cum;
    idx_t s = 1;
    for (;;) {
        tp_ensure(s - 1);
        if (tp_P[s - 1] >= k) break;
        s++;
    }
    idx_t m = 1 + (r - s);
    seq_t res = 0;
    for (idx_t i = 1; i <= m; i++) res += (seq_t)(m / i);
    return res;
}
