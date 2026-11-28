/*
 * A318271  The optimum crossing time for the Bridge and Torch problem, given
 *          that the crossing times for the group's members are given by the
 *          n-th partition in A026791.
 * https://oeis.org/A318271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice, changed
 * Formula:   a(n) = optimal Bridge-and-Torch crossing time for the n-th
 *            partition (parts ascending) in the concatenation A026791 of
 *            lexicographic partitions of 1,2,3,...; computed by unranking the
 *            partition with a counting table, then the standard greedy/DP
 *            f(k)=min(f(k-1)+t0+t[k-1], f(k-2)+t0+2*t1+t[k-1])
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>

static idx_t A318271_cnt_rows(idx_t N, idx_t *c, idx_t n, idx_t *row, idx_t *rank)
{
    idx_t W = N + 2;
    for (idx_t m = 0; m < W; ++m) c[m] = 1;
    for (idx_t r = 1; r <= N; ++r) {
        c[r * W + (N + 1)] = 0;
        for (idx_t m = N; m >= 1; --m) {
            if (m > r) c[r * W + m] = 0;
            else c[r * W + m] = c[r * W + m + 1] + c[(r - m) * W + m];
        }
    }
    idx_t cum = 0;
    for (idx_t r = 1; r <= N; ++r) {
        idx_t p = c[r * W + 1];
        if (cum + p >= n) {
            *row = r;
            *rank = n - cum - 1;
            return 1;
        }
        cum += p;
    }
    return 0;
}

seq_t a(idx_t n)
{
    idx_t N = 32;
    idx_t *c = 0;
    idx_t row = 0, k = 0;
    for (;;) {
        c = (idx_t *)malloc((N + 1) * (N + 2) * sizeof(idx_t));
        if (!c) return 0;
        if (A318271_cnt_rows(N, c, n, &row, &k)) break;
        free(c);
        N *= 2;
    }
    idx_t W = N + 2;
    idx_t *t = (idx_t *)malloc((row + 1) * sizeof(idx_t));
    if (!t) { free(c); return 0; }
    idx_t L = 0, rem = row, m = 1;
    while (rem > 0) {
        for (idx_t x = m; x <= rem; ++x) {
            idx_t cn = c[(rem - x) * W + x];
            if (k < cn) {
                t[L++] = x;
                rem -= x;
                m = x;
                break;
            }
            k -= cn;
        }
    }
    idx_t res;
    if (L == 1) res = t[0];
    else if (L == 2) res = t[1];
    else {
        idx_t f1 = t[0], f2 = t[1];
        res = 0;
        for (idx_t i = 3; i <= L; ++i) {
            idx_t o1 = f2 + t[0] + t[i - 1];
            idx_t o2 = f1 + t[0] + 2 * t[1] + t[i - 1];
            res = o1 < o2 ? o1 : o2;
            f1 = f2;
            f2 = res;
        }
    }
    free(t);
    free(c);
    return (seq_t)res;
}
