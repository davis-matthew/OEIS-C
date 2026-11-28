/*
 * A054170  Moebius transform of A000013 (starting at term 0).
 * https://oeis.org/A054170
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n+1} mu((n+1)/d) * A000013(d-1) for n >= 0, *
 *            where A000013(m) = Sum_{d|m} phi(2*d)*2^(m/d)/(2*m) for m > 0, *
 *            A000013(0) = 1
 * Range:     u8 n <= 12, u16 n <= 21, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   mobius_u64, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/totient_u64.h"
#include "../utils/mobius_u64.h"

static seq_t A000013_a(idx_t n)
{
    uint64_t N, d, rsum;
    seq_t total;

    if (n == 0)
        return (seq_t)1;

    N = 2 * (uint64_t)n;
    total = 0;
    rsum = 0;

    for (d = 1; d <= (uint64_t)n; d++) {
        uint64_t c, m, i, r;
        seq_t q;
        if ((uint64_t)n % d != 0)
            continue;
        c = totient_u64(2 * d);
        m = (uint64_t)n / d;
        q = (seq_t)(c / N);
        r = c % N;
        for (i = 0; i < m; i++) {
            q += q;
            r <<= 1;
            if (r >= N) {
                r -= N;
                q += 1;
            }
        }
        total += q;
        rsum += r;
    }
    total += (seq_t)(rsum / N);
    return total;
}

seq_t a(idx_t n)
{
    uint64_t d, M;
    seq_t pos, neg;

    M = (uint64_t)n + 1;
    pos = 0;
    neg = 0;
    for (d = 1; d <= M; d++) {
        int mu;
        if (M % d != 0)
            continue;
        mu = mobius_u64(M / d);
        if (mu == 0)
            continue;
        if (mu > 0)
            pos += A000013_a((idx_t)(d - 1));
        else
            neg += A000013_a((idx_t)(d - 1));
    }
    return pos - neg;
}
