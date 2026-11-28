/*
 * A176048  Triangle t(n,m) = A005185(m+1)+A005185(n-m+1)-A005185(n+1), read
 *          by rows 0<=m<=n.
 * https://oeis.org/A176048
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   t(n,m) = A005185(m+1) + A005185(n-m+1) - A005185(n+1), 0<=m<=n,
 *            read by rows; A005185(1)=A005185(2)=1,
 *            A005185(k)=A005185(k-A005185(k-1))+A005185(k-A005185(k-2))
 * Range:     i8 n <= 88, i16 n <= 88, i32 n <= 88, i64 n <= 88, i128 n <= 88,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 88 (2026-11-21)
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
    if (n == 0) return 0;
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
            idx_t idx1 = i - (idx_t)A005185_memo[i - 1];
            idx_t idx2 = i - (idx_t)A005185_memo[i - 2];
            A005185_memo[i] = A005185_memo[idx1] + A005185_memo[idx2];
        }
        A005185_memo_len = new_len;
    }
    return A005185_memo[n];
}

seq_t a(idx_t n) {
    /* find row r: largest r with r(r+1)/2 <= n */
    idx_t lo = 0, hi = 4294967296ULL;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo + 1) / 2;
        if (mid * (mid + 1) / 2 <= n) lo = mid;
        else hi = mid - 1;
    }
    idx_t r = lo;
    idx_t m = n - r * (r + 1) / 2;
    return A005185_a(m + 1) + A005185_a(r - m + 1) - A005185_a(r + 1);
}
