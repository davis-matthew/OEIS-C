/*
 * A128257  Inverse Moebius transform of A097807.
 * https://oeis.org/A128257
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  tabl, sign
 * Formula:   A051731 * A097807 as lower triangular matrices: T(n,k) =
 *            Sum_{j|n, k<=j<=n} (-1)^(j-k), 1<=k<=n; flattened by rows, a(0)
 *            is T(1,1)
 * Range:     i8 n <= 90, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 91 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A128257_row(uint64_t i) {
    uint64_t lo = 0, hi = 1;
    while ((unsigned __int128)hi * (hi + 1) / 2 <= i) hi *= 2;
    while (lo + 1 < hi) {
        uint64_t mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 <= i) lo = mid;
        else hi = mid;
    }
    return lo;
}

seq_t a(idx_t idx) {
    uint64_t i = idx;
    uint64_t r = A128257_row(i);
    uint64_t c = i - r * (r + 1) / 2;
    uint64_t n = r + 1, k = c + 1;
    long long sum = 0;
    for (uint64_t j = k; j <= n; j++) {
        if (n % j == 0) {
            sum += ((j - k) & 1) ? -1 : 1;
        }
    }
    return (seq_t)sum;
}
