/*
 * A097098  Triangle read by rows: T(n,k) is the number of peakless Motzkin
 *          paths of length n and having a total of k level steps (1,0) to the
 *          left of the first (1,1) step and to the right of the last (1,-1)
 *          step (i.e., total length of the two tails is k; can be easily
 *          expressed in terms of RNA secondary str...
 * https://oeis.org/A097098
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,k) with n = r(r+1)/2 + k, 0<=k<=r; T(r,r) = 1, T(r,k)
 *            = (k+1)*T(r-k,0) for k<r, T(0,0)=1, T(1,0)=0, T(m,0) = A(m) -
 *            2*A(m-1) + A(m-2) for m>=2, A = A004148 (A(0)=1, A(1)=1, A(m+1)
 *            = A(m) + Sum_{j=1..m-1} A(j)*A(m-1-j))
 * Range:     u8 n <= 65, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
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

static seq_t A097098_col0(idx_t m) {
    if (m == 0) return (seq_t)1;
    if (m == 1) return (seq_t)0;
    seq_t s = A004148_a(m) + A004148_a(m - 2);
    seq_t t = A004148_a(m - 1) * (seq_t)2;
    return s - t;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        r++;
    }
    idx_t k = n - start;
    if (k == r) return (seq_t)1;
    return (seq_t)(k + 1) * A097098_col0(r - k);
}
