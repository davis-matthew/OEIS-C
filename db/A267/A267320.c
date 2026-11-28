/*
 * A267320  Smallest m such that A267238(m) = n.
 * https://oeis.org/A267320
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  base, easy, nonn
 * Formula:   a(n) = smallest m with Sum_{digits d of m} d*(d+1)/2 = n;
 *            computed by min-coin-count DP over triangular numbers T(1..9),
 *            then greedy smallest-digit construction
 * Range:     u8 n <= 52, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 68 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    int *cnt = (int *)malloc((N + 1) * sizeof(int));
    if (!cnt) return (seq_t)0;
    cnt[0] = 0;
    for (size_t i = 1; i <= N; i++) {
        int best = 1 << 30;
        for (int d = 1; d <= 9; d++) {
            size_t t = (size_t)(d * (d + 1) / 2);
            if (t <= i && cnt[i - t] + 1 < best) best = cnt[i - t] + 1;
        }
        cnt[i] = best;
    }
    seq_t res = 0;
    size_t rem = N;
    while (rem > 0) {
        for (int d = 1; d <= 9; d++) {
            size_t t = (size_t)(d * (d + 1) / 2);
            if (t <= rem && cnt[rem - t] == cnt[rem] - 1) {
                res = res * 10 + (seq_t)d;
                rem -= t;
                break;
            }
        }
    }
    free(cnt);
    return res;
}
