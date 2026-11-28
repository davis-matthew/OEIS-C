/*
 * A244398  Number of unlabeled rooted trees with n nodes and maximal
 *          outdegree (branching factor) 2.
 * https://oeis.org/A244398
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001190(n+1) - 1, where A001190 (Wedderburn-Etherington)
 *            has b(0)=0, b(1)=1, b(2n-1) = Sum_{k=1..n} b(k)*b(2n-k), b(2n) =
 *            Sum_{k=1..n-1} b(k)*b(2n-k) + b(n)*(b(n)+1)/2
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 30, u64 n <= 55, u128 n <= 105,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t A001190_a(idx_t n) {
    static seq_t *memo = NULL;
    static idx_t memo_cap = 0;
    static idx_t memo_len = 0;

    if (memo == NULL) {
        memo_cap = 16;
        memo = mem_new(seq_t, memo_cap);
        memo[0] = 0;
        memo[1] = 1;
        memo_len = 2;
    }

    if (n < memo_len) {
        return memo[n];
    }

    if (memo_cap <= n) {
        while (memo_cap <= n) {
            memo_cap *= 2;
        }
        seq_t *new_memo = mem_new(seq_t, memo_cap);
        for (idx_t i = 0; i < memo_len; i++) {
            new_memo[i] = memo[i];
        }
        mem_free(memo);
        memo = new_memo;
    }

    for (idx_t i = memo_len; i <= n; i++) {
        seq_t result = 0;
        if (i % 2 == 1) {
            idx_t k = (i - 1) / 2;
            for (idx_t j = 1; j <= k; j++) {
                result = result + memo[j] * memo[i - j];
            }
        } else {
            idx_t k = i / 2;
            for (idx_t j = 1; j < k; j++) {
                result = result + memo[j] * memo[i - j];
            }
            seq_t ak = memo[k];
            result = result + ak * (ak + 1) / 2;
        }
        memo[i] = result;
    }
    memo_len = n + 1;

    return memo[n];
}

seq_t a(idx_t n) {
    return A001190_a(n + 1) - 1;
}
