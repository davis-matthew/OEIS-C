/*
 * A174199  Bisection of A137921.
 * https://oeis.org/A174199
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A137921(2*n), where A137921(m) = number of divisors d of
 *            m such that d+1 does not divide m
 * Range:     u8 n <= 5000, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static void A174199_count_special(uint64_t m, size_t idx, uint64_t cur, const uint64_t *pr,
                                  const uint64_t *ex, size_t cnt, uint64_t *special)
{
    if (idx == cnt) {
        if (cur == UINT64_MAX) return;
        uint64_t next = cur + 1;
        if (m % next == 0) (*special)++;
        return;
    }
    uint64_t mult = 1;
    for (uint64_t e = 0; e <= ex[idx]; ++e) {
        A174199_count_special(m, idx + 1, cur * mult, pr, ex, cnt, special);
        if (e < ex[idx]) mult *= pr[idx];
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t m = (uint64_t)n * 2;
    size_t cnt = 0;
    uint64_t pr[64];
    uint64_t ex[64];
    factor_u64(m, pr, ex, &cnt);

    uint64_t total = 1;
    for (size_t i = 0; i < cnt; ++i)
        total *= (ex[i] + 1);

    uint64_t special = 0;
    A174199_count_special(m, 0, 1, pr, ex, cnt, &special);

    return (seq_t)(total - special);
}
