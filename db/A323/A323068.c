/*
 * A323068  Number of divisors d of n such that A049820(d) > 0 and A049820(d)
 *          is also a divisor of n.
 * https://oeis.org/A323068
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{d|n} [A049820(d) > 0 and A049820(d) | n], A049820(d)
 *            = d - tau(d)
 * Range:     u8 n <= 10080, u16 n <= 10080, u32 n <= 10080, u64 n <= 10080,
 *            u128 n <= 10080, big any n
 * Validated: full, pass, 10080 terms through n = 10080 (2026-11-26)
 * Helpers:   factor_u64, num_divisors
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/num_divisors.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    size_t total = 1;
    for (size_t i = 0; i < cnt; ++i) total *= (size_t)(ex[i] + 1);

    uint64_t *divs = (uint64_t *)malloc(total * sizeof(uint64_t));
    if (!divs) return 0;
    size_t len = 1;
    divs[0] = 1;
    for (size_t i = 0; i < cnt; ++i) {
        size_t cur = len;
        uint64_t pw = 1;
        for (uint64_t e = 1; e <= ex[i]; ++e) {
            pw *= pr[i];
            for (size_t j = 0; j < cur; ++j) divs[len++] = divs[j] * pw;
        }
    }

    uint64_t nn = (uint64_t)n;
    uint64_t count = 0;
    for (size_t k = 0; k < len; ++k) {
        uint64_t d = divs[k];
        uint64_t t = num_divisors(d);
        uint64_t v = d - t;
        if (v > 0 && nn % v == 0) ++count;
    }
    free(divs);
    return (seq_t)count;
}
