/*
 * A192684  Floor-Sqrt transform of numbers of A004148 (secondary structures).
 * https://oeis.org/A192684
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(sqrt(A004148(n))), where A004148(0)=A004148(1)=1,
 *            A004148(m+1) = A004148(m) + Sum_{k=1..m-1}
 *            A004148(k)*A004148(m-1-k)
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 28, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t A004148_a(idx_t n) {
    static seq_t *memo = NULL;
    static idx_t memo_len = 0;

    if (n >= memo_len) {
        idx_t new_len = n + 1;
        seq_t *new_memo = mem_new(seq_t, new_len);

        if (memo) {
            mem_copy(new_memo, memo, memo_len * sizeof(seq_t));
            mem_free(memo);
        }

        if (new_len > 0) new_memo[0] = 1;
        if (new_len > 1) new_memo[1] = 1;

        idx_t start = memo_len > 2 ? memo_len : 2;
        for (idx_t i = start; i < new_len; i++) {
            new_memo[i] = new_memo[i-1];
            for (idx_t k = 1; k < i - 1; k++) {
                new_memo[i] += new_memo[k] * new_memo[i-2-k];
            }
        }

        memo = new_memo;
        memo_len = new_len;
    }

    return memo[n];
}

static seq_t A192684_isqrt(seq_t x) {
    if (x < 2) return x;
    seq_t lo = 1, hi = x;
    /* invariant: lo*lo <= x, answer in [lo, hi] */
    while (lo < hi) {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n) {
    return A192684_isqrt(A004148_a(n));
}
