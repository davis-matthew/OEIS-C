/*
 * A385812  Numbers k such that A063655(k) > A063655(k+1).
 * https://oeis.org/A385812
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k >= 1 with A063655(k) > A063655(k+1), where
 *            A063655(k) = Min_{d|k} (k/d + d); found by direct search
 * Range:     u8 n <= 114, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

static uint64_t A063655_f(uint64_t k)
{
    uint64_t d = 1;
    while ((d + 1) * (d + 1) <= k) d++;
    for (; d >= 1; --d) {
        if (k % d == 0) return d + k / d;
    }
    return k + 1;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t k = 1;
    uint64_t fk = A063655_f(1);
    for (;;) {
        uint64_t fk1 = A063655_f(k + 1);
        if (fk > fk1) {
            cnt++;
            if (cnt == (uint64_t)n) return (seq_t)k;
        }
        fk = fk1;
        k++;
    }
}
