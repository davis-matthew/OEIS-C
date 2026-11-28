/*
 * A168496  The positions of non-single or nonisolated numbers in A001477.
 * https://oeis.org/A168496
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = 1 + A167707(n); search: A167707 lists the m >= 0 that are
 *            neither isolated primes (p prime, p-2 and p+2 not prime) nor
 *            averages of twin primes (m-1 and m+1 both prime); a(n) = (n-th
 *            such m) + 1
 * Range:     u8 n <= 71, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static bool A168496_pr(uint64_t x) {
    return x >= 2 && is_prime_u64(x);
}

static bool A168496_single(uint64_t m) {
    if (A168496_pr(m)) {
        bool lo = (m >= 2) && A168496_pr(m - 2);
        bool hi = A168496_pr(m + 2);
        return !lo && !hi;
    }
    if (m >= 1 && A168496_pr(m - 1) && A168496_pr(m + 1)) return true;
    return false;
}

seq_t a(idx_t n) {
    idx_t cnt = 0;
    uint64_t m = 0;
    for (;; m++) {
        if (!A168496_single(m)) {
            cnt++;
            if (cnt == n) break;
        }
    }
    return (seq_t)m + 1;
}
