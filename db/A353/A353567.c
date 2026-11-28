/*
 * A353567  Number of divisors d of n such that d is a multiple of its prime
 *          shadow A181819(d).
 * https://oeis.org/A353567
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of divisors d of n with A181819(d) | d; computed
 *            by enumerating divisors via the factorization of n and tracking
 *            each divisor's prime shadow
 * Range:     u8 n <= 65537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/factor_u64.h"

static uint64_t A353567_kth_prime(uint64_t k)
{
    uint64_t c = 1, found = 0;
    while (found < k) {
        c++;
        int ok = 1;
        for (uint64_t d = 2; d * d <= c; d++) {
            if (c % d == 0) { ok = 0; break; }
        }
        if (ok) found++;
    }
    return c;
}

static uint64_t A353567_count(const uint64_t *pr, const uint64_t *ex, size_t cnt,
                              size_t i, uint64_t d, uint64_t sh, const uint64_t *kp)
{
    if (i == cnt) return (d % sh == 0) ? 1 : 0;
    uint64_t total = A353567_count(pr, ex, cnt, i + 1, d, sh, kp);
    uint64_t cur = d;
    for (uint64_t e = 1; e <= ex[i]; e++) {
        cur *= pr[i];
        total += A353567_count(pr, ex, cnt, i + 1, cur, sh * kp[e], kp);
    }
    return total;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, primes, exps, &cnt);
    uint64_t kp[65];
    kp[0] = 1;
    uint64_t maxe = 0;
    for (size_t i = 0; i < cnt; i++) if (exps[i] > maxe) maxe = exps[i];
    for (uint64_t e = 1; e <= maxe; e++) kp[e] = A353567_kth_prime(e);
    return (seq_t)A353567_count(primes, exps, cnt, 0, 1, 1, kp);
}
