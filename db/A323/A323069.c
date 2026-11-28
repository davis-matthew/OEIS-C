/*
 * A323069  Number of divisors d of n such that A049820(d) > 1 and A049820(d)
 *          is also a divisor of n.
 * https://oeis.org/A323069
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} [A049820(d) > 1 and A049820(d) | n], A049820(d)
 *            = d - tau(d)
 * Range:     u8 n <= 10080, u16 n <= 10080, u32 n <= 10080, u64 n <= 10080,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10080 terms through n = 10080 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/factor_u64.h"

static uint64_t A323069_n;
static uint64_t A323069_pr[64];
static uint64_t A323069_ex[64];
static size_t A323069_cnt;
static uint64_t A323069_total;

static void A323069_rec(size_t i, uint64_t d, uint64_t tau)
{
    if (i == A323069_cnt) {
        uint64_t m = d - tau;
        if (m > 1 && A323069_n % m == 0) A323069_total++;
        return;
    }
    uint64_t cur = d;
    for (uint64_t e = 0; e <= A323069_ex[i]; e++) {
        A323069_rec(i + 1, cur, tau * (e + 1) * 1 / 1 == 0 ? tau : tau * (A323069_ex[i] >= 0 ? (e + 1) : 1));
        if (e < A323069_ex[i]) cur *= A323069_pr[i];
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    A323069_n = (uint64_t)n;
    A323069_cnt = 0;
    A323069_total = 0;
    factor_u64(A323069_n, A323069_pr, A323069_ex, &A323069_cnt);
    A323069_rec(0, 1, 1);
    return (seq_t)A323069_total;
}
