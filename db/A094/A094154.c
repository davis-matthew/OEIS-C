/*
 * A094154  Bisection of A000939.
 * https://oeis.org/A094154
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000939(2n+1) = A002619(2n+1)/2, where A002619(m) =
 *            (1/m^2) * Sum_{d|m} phi(m/d)^2 * d! * (m/d)^d
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 10, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"

/* value represented as q*D + r with 0 <= r < D; multiply it by k */
static void A094154_mulk(seq_t *q, uint64_t *r, uint64_t k, uint64_t D) {
    uint64_t t = *r * k;
    *q = *q * (seq_t)k + (seq_t)(t / D);
    *r = t % D;
}

seq_t a(idx_t n) {
    uint64_t N = 2 * (uint64_t)n + 1;
    uint64_t D = 2 * N * N;
    seq_t Q = 0;
    uint64_t R = 0;
    for (uint64_t d = 1; d <= N; d++) {
        if (N % d != 0) continue;
        uint64_t m = N / d;
        uint64_t ph = totient_u64(m);
        seq_t q = 0;
        uint64_t r = ph * ph;
        for (uint64_t i = 2; i <= d; i++) A094154_mulk(&q, &r, i, D);
        if (m > 1)
            for (uint64_t i = 0; i < d; i++) A094154_mulk(&q, &r, m, D);
        Q += q;
        R += r;
    }
    return Q + (seq_t)(R / D);
}
