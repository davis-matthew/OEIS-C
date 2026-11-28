/*
 * A387902  Index of A002313(n) in A005529.
 * https://oeis.org/A387902
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of p in A005529, where p is the n-th prime of
 *            A002313 (p=2 or p==1 mod 4). Computed by scanning k=1,2,... and
 *            counting primitive prime factors of k^2+1 in order of discovery
 *            (q is new at k iff 2k<q, or q=2 at k=1) until p is reached
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static bool a387902_is_prime(uint64_t m) {
    if (m < 2) return false;
    if (m % 2 == 0) return m == 2;
    for (uint64_t i = 3; i * i <= m; i += 2) {
        if (m % i == 0) return false;
    }
    return true;
}

seq_t a(idx_t n) {
    uint64_t p = 2;
    if (n > 1) {
        uint64_t count = 1;
        uint64_t c = 1;
        while (count < (uint64_t)n) {
            c += 4;
            if (a387902_is_prime(c)) count++;
        }
        p = c;
    }

    uint64_t idx = 0;
    for (uint64_t k = 1;; k++) {
        uint64_t m = k * k + 1;
        if (m % 2 == 0) {
            /* q = 2, new only at k = 1 */
            if (k == 1) {
                idx++;
                if (p == 2) return (seq_t)idx;
            }
            while (m % 2 == 0) m /= 2;
        }
        for (uint64_t d = 3; d * d <= m; d += 2) {
            if (m % d == 0) {
                if (2 * k < d) {
                    idx++;
                    if (d == p) return (seq_t)idx;
                }
                while (m % d == 0) m /= d;
            }
        }
        if (m > 1) {
            if (2 * k < m) {
                idx++;
                if (m == p) return (seq_t)idx;
            }
        }
    }
}
