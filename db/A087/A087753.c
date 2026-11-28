/*
 * A087753  a(n) = least k such that A005185(k)=n; or 0 if there is no such k.
 * https://oeis.org/A087753
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A005185(k) = n, else 0; computed by
 *            search over the Hofstadter Q-sequence A005185(1)=A005185(2)=1,
 *            A005185(k) = A005185(k-A005185(k-1)) + A005185(k-A005185(k-2)),
 *            up to k <= 4n+200
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

static uint64_t *q_memo = NULL;
static uint64_t q_len = 0;

seq_t a(idx_t n) {
    if (n == 0) return 0;
    uint64_t limit = (uint64_t)n * 4 + 200;
    if (limit + 1 > q_len) {
        uint64_t *p = (uint64_t *)malloc((size_t)(limit + 1) * sizeof(uint64_t));
        if (p == NULL) return 0;
        uint64_t start = 3;
        if (q_memo != NULL) {
            memcpy(p, q_memo, (size_t)q_len * sizeof(uint64_t));
            free(q_memo);
            start = q_len;
        } else {
            p[0] = 0; p[1] = 1; p[2] = 1;
        }
        q_memo = p;
        for (uint64_t i = start; i <= limit; i++) {
            uint64_t d1 = q_memo[i - 1], d2 = q_memo[i - 2];
            if (d1 >= i || d2 >= i) { q_memo[i] = 0; continue; }
            q_memo[i] = q_memo[i - d1] + q_memo[i - d2];
        }
        q_len = limit + 1;
    }
    for (uint64_t k = 1; k < q_len && k <= limit; k++) {
        if (q_memo[k] == (uint64_t)n) return (seq_t)k;
    }
    return 0;
}
