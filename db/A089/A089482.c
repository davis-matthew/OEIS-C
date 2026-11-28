/*
 * A089482  Number of real {0,1}-matrices having permanent = 1.
 * https://oeis.org/A089482
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n! * A003024(n), where A003024(n) = Sum_{k=1..n}
 *            (-1)^(k+1)*C(n,k)*2^(k*(n-k))*A003024(n-k), A003024(0) = 1
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 6, u64 n <= 8, u128 n <= 12,
 *            big any n
 * Validated: full, pass, 74 terms through n = 73 (2026-11-26)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/pow2.h"
#include "../utils/mem.h"

static seq_t *A003024_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t A003024_a(idx_t n) {
    if (n == 0) return 1;

    seq_t *dp = A003024_alloc_zero(n + 1);
    seq_t *C = A003024_alloc_zero(n + 1);
    dp[0] = 1;
    C[0] = 1;

    for (idx_t i = 1; i <= n; i++) {
        for (idx_t k = i; k >= 1; k--)
            C[k] += C[k - 1];

        seq_t pos = 0, neg = 0;
        for (idx_t k = 1; k <= i; k++) {
            seq_t term = C[k] * pow2(k * (i - k)) * dp[i - k];
            if (k & 1) pos += term;
            else neg += term;
        }
        dp[i] = pos - neg;
    }

    seq_t result = dp[n];
    mem_free(dp);
    mem_free(C);
    return result;
}

seq_t a(idx_t n) {
    seq_t r = A003024_a(n);
    for (idx_t i = 2; i <= n; i++) r *= (seq_t)i;
    return r;
}
