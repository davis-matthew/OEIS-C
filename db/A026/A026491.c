/*
 * A026491  a(n) = least k > a(n-1) such that A001285(k-1) = A001285(n-1) for
 *          n >= 1.
 * https://oeis.org/A026491
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 1; a(n) = least k > a(n-1) such that A001285(k-1) =
 *            A001285(n-1), computed by a greedy scan
 * Range:     u8 n <= 126, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A001285_a(uint64_t m) {
    return (__builtin_popcountll((unsigned long long)m) & 1) ? 2 : 1;
}

seq_t a(idx_t n) {
    uint64_t k = 1;
    for (uint64_t i = 1; i <= (uint64_t)n; i++) {
        int target = A001285_a(i - 1);
        k++;
        while (A001285_a(k - 1) != target) k++;
    }
    return (seq_t)k;
}
