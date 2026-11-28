/*
 * A400257  If n is in A400256, then a(n) is the number of steps to reach 1
 *          when iterating A003415 (arithmetic derivative), otherwise a(n) =
 *          0.
 * https://oeis.org/A400257
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A051903(n)+1-A010051(n) if n is in A400256 (checked by
 *            iterating A003415 and testing that the max exponent drops by 1
 *            each step until a prime), else 0
 * Range:     u8 n <= 33614, u16 n <= 33614, u32 n <= 33614, u64 n <= 33614,
 *            u128 n <= 33614, big any n
 * Validated: full, pass, 33614 terms through n = 33614 (2026-11-26)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"

static uint64_t A400257_steps(uint64_t k) {
    uint64_t pr[64], ex[64];
    size_t cnt;
    uint64_t cur = k;
    int expected = -1;
    uint64_t e0 = 0;
    for (;;) {
        if (cur < 2) return 0;
        cnt = 0;
        factor_u64(cur, pr, ex, &cnt);
        uint64_t mx = 0, d = 0;
        for (size_t i = 0; i < cnt; ++i) {
            if (ex[i] > mx) mx = ex[i];
            d += (cur / pr[i]) * ex[i];
        }
        bool prime = (cnt == 1 && ex[0] == 1);
        if (expected < 0) { expected = (int)mx; e0 = mx; }
        if (prime) {
            if (expected <= 1) {
                /* steps = e0 + 1 - (k is prime) */
                return (k == cur) ? 1 : e0 + 1;
            }
            return 0;
        }
        if (expected < 1 || (int)mx != expected) return 0;
        expected--;
        cur = d;
    }
}

seq_t a(idx_t n) {
    if (n < 2) return (seq_t)0;
    return (seq_t)A400257_steps((uint64_t)n);
}
