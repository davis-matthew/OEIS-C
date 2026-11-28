/*
 * A036661  Number of n-node rooted labeled trees with deg <= 4 at root and
 *          outdegree <= 2 elsewhere.
 * https://oeis.org/A036661
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   A(x) = cycle_index(S4, f) with f = A001190(x)/x, i.e. a(n) =
 *            [x^n] (f(x)^4 + 6 f(x)^2 f(x^2) + 3 f(x^2)^2 + 8 f(x) f(x^3) + 6
 *            f(x^4))/24; the sum is exact and equals 24*a(n); the first terms
 *            are a(0)=1, a(1)=1, a(2)=2
 * Range:     u8 n <= 4, u16 n <= 11, u32 n <= 25, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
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
    if (n < memo_len) return memo[n];

    while (memo_cap <= n) memo_cap *= 2;
    seq_t *new_memo = mem_new(seq_t, memo_cap);
    for (idx_t i = 0; i < memo_len; i++) new_memo[i] = memo[i];
    mem_free(memo);
    memo = new_memo;

    for (idx_t i = memo_len; i <= n; i++) {
        seq_t result = 0;
        if (i % 2 == 1) {
            idx_t k = (i - 1) / 2;
            for (idx_t j = 1; j <= k; j++) result = result + memo[j] * memo[i - j];
        } else {
            idx_t k = i / 2;
            for (idx_t j = 1; j < k; j++) result = result + memo[j] * memo[i - j];
            seq_t ak = memo[k];
            result = result + ak * (ak + 1) / 2;
        }
        memo[i] = result;
    }
    memo_len = n + 1;
    return memo[n];
}

static seq_t A036661_fk(const seq_t *c, idx_t k, idx_t i) {
    return (i % k == 0) ? c[i / k] : (seq_t)0;
}

seq_t a(idx_t n) {
    seq_t *c = mem_new(seq_t, n + 1);
    seq_t *p1 = mem_new(seq_t, n + 1);
    for (idx_t i = 0; i <= n; i++) c[i] = A001190_a(i + 1);

    /* p1 = f^2 truncated */
    for (idx_t m = 0; m <= n; m++) {
        seq_t s = 0;
        for (idx_t i = 0; i <= m; i++) s = s + c[i] * c[m - i];
        p1[m] = s;
    }

    seq_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;
    for (idx_t i = 0; i <= n; i++) {
        t1 = t1 + p1[i] * p1[n - i];
        t2 = t2 + p1[i] * A036661_fk(c, 2, n - i);
        t3 = t3 + A036661_fk(c, 2, i) * A036661_fk(c, 2, n - i);
        t4 = t4 + c[i] * A036661_fk(c, 3, n - i);
    }
    t5 = A036661_fk(c, 4, n);

    seq_t total = t1 + 6 * t2 + 3 * t3 + 8 * t4 + 6 * t5;
    mem_free(c);
    mem_free(p1);
    return total / 24;
}
