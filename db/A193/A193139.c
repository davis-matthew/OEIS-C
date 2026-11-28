/*
 * A193139  Number of symmetric satins of order n.
 * https://oeis.org/A193139
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = A157230(n) - 1, where A157230(n) = 2^(f(e2) + d - 1), e2
 *            = valuation of 2 in n, d = number of distinct odd primes
 *            dividing n, f(e2) = (e2>=2) + (e2>=3)
 * Range:     u8 n <= 120, u16 n <= 120, u32 n <= 120, u64 n <= 120,
 *            u128 n <= 120, big any n
 * Validated: partial, pass, 118 terms through n = 120 (2026-11-21)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static seq_t A157230_a(idx_t n)
{
    if (n <= 2) return 0;

    uint64_t nn = (uint64_t) n;
    uint64_t primes[64], exps[64];
    size_t cnt;

    factor_u64(nn, primes, exps, &cnt);

    uint64_t e2 = 0;
    unsigned distinct_odd = 0;

    for (size_t i = 0; i < cnt; ++i) {
        if (primes[i] == 2ULL) {
            e2 = exps[i];
        } else {
            ++distinct_odd;
        }
    }

    unsigned f_e2 = (e2 >= 2) + (e2 >= 3);
    unsigned ex = f_e2 + distinct_odd - 1;

    return ((seq_t)1 << ex);
}

seq_t a(idx_t n)
{
    return A157230_a(n) - 1;
}
