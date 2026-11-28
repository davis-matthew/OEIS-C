/*
 * A205843  The least number j such that 3 divides s(k)-s(j), where
 *          k(n)=A205842(n) and s(k) denotes the (k+1)-st Fibonacci number.
 * https://oeis.org/A205843
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = the j of the n-th pair (k,j), 0<j<k, s(k) == s(j) (mod
 *            3), pairs ordered by k then j; s(k)=Fibonacci(k+1). Computed by
 *            direct search
 * Range:     u8 n <= 60, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const int pat[8] = {1, 2, 0, 2, 2, 1, 0, 1};
    idx_t cnt[3] = {0, 0, 0};
    idx_t cum = 0;
    idx_t k;
    for (k = 1; ; k++) {
        int r = pat[(k - 1) & 7U];
        idx_t c = cnt[r];
        if (cum + c >= n) {
            idx_t want = n - cum; /* 1-based among matching j */
            idx_t seen = 0;
            for (idx_t j = 1; j < k; j++) {
                if (pat[(j - 1) & 7U] == r) {
                    seen++;
                    if (seen == want) return (seq_t)j;
                }
            }
        }
        cum += c;
        cnt[r]++;
    }
}
