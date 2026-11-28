/*
 * A108585  a(n) = a(n-1) + 2*A005185(n+1), with a(1) = 2.
 * https://oeis.org/A108585
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = a(n-1) + 2*A005185(n+1), a(1) = 2;
 *            A005185(1)=A005185(2)=1, A005185(n) = A005185(n-A005185(n-1)) +
 *            A005185(n-A005185(n-2))
 * Range:     u8 n <= 18, u16 n <= 355, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A005185_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A005185_memo = NULL;
static idx_t A005185_memo_len = 0;

static seq_t A005185_a(idx_t n) {
    if (n <= 0) return 0;
    if (n <= 2) return 1;

    if (n >= A005185_memo_len) {
        idx_t old_len = A005185_memo_len;
        idx_t new_len = n + 1;
        A005185_memo = A005185_grow_zero(A005185_memo, old_len, new_len);

        if (old_len == 0) {
            A005185_memo[1] = 1;
            A005185_memo[2] = 1;
            old_len = 3;
        }

        for (idx_t i = old_len; i <= n; i++) {
            idx_t idx1 = i - (idx_t)A005185_memo[i-1];
            idx_t idx2 = i - (idx_t)A005185_memo[i-2];
            A005185_memo[i] = A005185_memo[idx1] + A005185_memo[idx2];
        }

        A005185_memo_len = new_len;
    }

    return A005185_memo[n];
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    A005185_a(n + 1);
    seq_t s = 2;
    for (idx_t k = 2; k <= n; k++) {
        s += (seq_t)2 * A005185_a(k + 1);
    }
    return s;
}
