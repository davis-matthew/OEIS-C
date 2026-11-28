/*
 * A284173  a(n) = (Sum_{k=1..n} q(k+1-q(k))) mod n where q(k) = A005185(k).
 * https://oeis.org/A284173
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (Sum_{k=1..n} q(k+1-q(k))) mod n, q = A005185
 *            (q(1)=q(2)=1, q(n)=q(n-q(n-1))+q(n-q(n-2)))
 * Range:     u8 n <= 255, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A005185_memo = NULL;
static idx_t A005185_len = 0;

static seq_t A005185_a(idx_t n) {
    if (n <= 0) return 0;
    if (n <= 2) return 1;
    if (n >= A005185_len) {
        idx_t newlen = n + 1;
        seq_t *p = mem_new(seq_t, (size_t)newlen);
        idx_t i;
        if (A005185_memo != NULL) {
            mem_copy(p, A005185_memo, (size_t)A005185_len * sizeof(seq_t));
            mem_free(A005185_memo);
        }
        A005185_memo = p;
        i = A005185_len;
        if (i < 3) {
            A005185_memo[1] = 1;
            A005185_memo[2] = 1;
            i = 3;
        }
        for (; i <= n; i++) {
            idx_t i1 = i - (idx_t)A005185_memo[i - 1];
            idx_t i2 = i - (idx_t)A005185_memo[i - 2];
            A005185_memo[i] = A005185_memo[i1] + A005185_memo[i2];
        }
        A005185_len = newlen;
    }
    return A005185_memo[n];
}

seq_t a(idx_t n) {
    seq_t s = 0;
    seq_t m = (seq_t)n;
    idx_t k;
    if (n == 0) return 0;
    A005185_a(n);
    for (k = 1; k <= n; k++) {
        idx_t q = (idx_t)A005185_a(k);
        s = (s + A005185_a(k + 1 - q)) % m;
    }
    return s;
}
