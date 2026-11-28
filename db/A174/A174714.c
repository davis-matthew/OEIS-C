/*
 * A174714  Triangle read by rows, Q*M; Q = an infinite lower triangular
 *          matrix with A000726 shifted down thrice, M = triangle A174712, the
 *          diagonalized variant of A000041.
 * https://oeis.org/A174714
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   T(n,k) = A000041(k) * A000726(n-3k), 0 <= k <= floor(n/3); a(n)
 *            = the n-th term of T read by rows
 * Range:     u8 n <= 44, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t A174714_p726(idx_t n) {
    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));
    dp[0] = 1;
    for (idx_t k = 1; k <= n; k++) {
        if (k % 3 != 0) {
            for (idx_t i = k; i <= n; i++) dp[i] += dp[i - k];
        }
    }
    seq_t r = dp[n];
    mem_free(dp);
    return r;
}

static seq_t A174714_p41(idx_t n) {
    seq_t *dp = mem_new(seq_t, (size_t)(n + 1));
    dp[0] = 1;
    for (idx_t k = 1; k <= n; k++) {
        for (idx_t i = k; i <= n; i++) dp[i] += dp[i - k];
    }
    seq_t r = dp[n];
    mem_free(dp);
    return r;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    idx_t rem = n;
    for (;;) {
        idx_t len = r / 3 + 1;
        if (rem < len) break;
        rem -= len;
        r++;
    }
    idx_t c = rem;
    return A174714_p41(c) * A174714_p726(r - 3 * c);
}
