/*
 * A126573  a(n) = sum of terms in n-th row of triangle A126571.
 * https://oeis.org/A126573
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} (n-th positive integer coprime to m), the
 *            row sum of A126571 (computed directly)
 * Range:     u8 n <= 12, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"

/* k-th positive integer coprime to m (k >= 1), using periodicity mod m. */
static uint64_t A126573_kth_coprime(uint64_t k, uint64_t m) {
    uint64_t phi = 0, x;
    for (x = 1; x <= m; x++)
        if (gcd_u64(m, x) == 1) phi++;
    uint64_t q = (k - 1) / phi;
    uint64_t rem = (k - 1) % phi;   /* want (rem+1)-th coprime in [1,m] */
    uint64_t cnt = 0, val = 1;
    for (x = 1; x <= m; x++) {
        if (gcd_u64(m, x) == 1) {
            if (cnt == rem) { val = x; break; }
            cnt++;
        }
    }
    return q * m + val;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t m;
    for (m = 1; m <= n; m++)
        s += (seq_t)A126573_kth_coprime((uint64_t)n, (uint64_t)m);
    return s;
}
