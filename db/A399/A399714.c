/*
 * A399714  a(n) = -1 - A010815(n-1) - Sum_{k=1..n-2} A010815(k)*2^(n-2-k) for
 *          n >= 3.
 * https://oeis.org/A399714
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = -1 - A010815(n-1) - Sum_{k=1..n-2} A010815(k)*2^(n-2-k),
 *            n>=3
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 34, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A010815_e(idx_t n) {
    if (n == 0) return 1;
    for (idx_t m = 1; ; ++m) {
        idx_t g1 = m * (3 * m - 1) / 2;
        idx_t g2 = m * (3 * m + 1) / 2;
        if (g1 > n) break;
        if (g1 == n || g2 == n) return (m & 1) ? -1 : 1;
    }
    return 0;
}

seq_t a(idx_t n) {
    seq_t P = 0, N = 0;
    for (idx_t k = 1; k + 2 <= n; ++k) {
        int e = A010815_e(k);
        P = P * 2;
        N = N * 2;
        if (e == 1) P += 1;
        else if (e == -1) N += 1;
    }
    int e = A010815_e(n - 1);
    seq_t r = N - P;
    if (e == 1) r -= 2;
    else if (e == 0) r -= 1;
    return r;
}
