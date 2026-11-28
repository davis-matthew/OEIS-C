/*
 * A059078  Number of orientable necklaces with 2n beads and two colors which
 *          when turned over produce their own color complement.
 * https://oeis.org/A059078
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000029(2*n) - A000013(2*n) - 2^(n-1) for n >= 1, a(0) =
 *            0
 * Range:     u8 n <= 10, u16 n <= 18, u32 n <= 34, u64 n <= 66, u128 n <= 130,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   pow2_u64, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/pow2_u64.h"
#include "../utils/totient_u64.h"

static seq_t A000029_a(idx_t n)
{
    unsigned long long M, R, d;
    seq_t Q, half;

    if (n == 0) return 1;
    if (n == 1) return 2;
    if (n == 2) return 3;

    M = 2ULL * (unsigned long long)n;
    Q = 0;
    R = 0;
    for (d = 1; d <= (unsigned long long)n; d++) {
        unsigned long long m, i, r, ph;
        seq_t q;
        if ((unsigned long long)n % d != 0) continue;
        m = (unsigned long long)n / d;
        q = 0;
        r = 1;
        for (i = 0; i < m; i++) {
            q += q;
            r += r;
            if (r >= M) {
                r -= M;
                q += 1;
            }
        }
        ph = totient_u64(d);
        Q += q * (seq_t)ph;
        R += r * ph;
        Q += (seq_t)(R / M);
        R %= M;
    }

    if (n & 1)
        half = pow2_u64(((unsigned long long)n - 1) / 2);
    else
        half = pow2_u64((unsigned long long)n / 2 - 2) * 3;

    return Q + half;
}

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
    seq_t r;
    if (n == 0)
        return 0;
    r = A000029_a(2 * n);
    r -= A000013_a(2 * n);
    r -= pow2_u64((uint64_t)n - 1);
    return r;
}
