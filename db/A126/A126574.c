/*
 * A126574  a(n) = product of terms in n-th row of triangle A126571.
 * https://oeis.org/A126574
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{m=1..n} (n-th positive integer coprime to m),
 *            i.e. row n of A126571 multiplied together
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 8, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/gcd_u64.h"

static uint64_t A126574_kth_coprime(uint64_t k, uint64_t m) {
    uint64_t num = 0, count = 0;
    while (count < k) {
        ++num;
        if (gcd_u64(m, num) == 1) ++count;
    }
    return num;
}

seq_t a(idx_t n) {
    seq_t prod = 1;
    if (n == 0) return prod;
    for (uint64_t m = 1; m <= (uint64_t)n; ++m) {
        prod *= (seq_t)A126574_kth_coprime((uint64_t)n, m);
    }
    return prod;
}
