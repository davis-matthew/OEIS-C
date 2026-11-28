/*
 * A379646  Irregular triangle T(n,k) where row n contains the trajectory of
 *          recursive mappings of A001175(x) starting with x = n and ending at
 *          fixed point A235249(n).
 * https://oeis.org/A379646
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   flattened irregular triangle; row n = n, P(n), P(P(n)), ...
 *            until the fixed point A235249(n) (listed once), where P =
 *            A001175 (Pisano period). a(N) = N-th term of the concatenated
 *            rows (computed by walking rows)
 * Range:     u8 n <= 72, u16 n <= 10141, u32 n <= 10141, u64 n <= 10141,
 *            u128 n <= 10141, big any n
 * Validated: full, pass, 10141 terms through n = 10141 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"

static uint64_t A379646_lcm(uint64_t x, uint64_t y) {
    return x / gcd_u64(x, y) * y;
}

static uint64_t A379646_pp(uint64_t p) {
    if (p == 2) return 3;
    if (p == 5) return 20;
    uint64_t f0 = 0, f1 = 1, k = 0;
    do {
        uint64_t f2 = (f0 + f1) % p;
        f0 = f1;
        f1 = f2;
        k++;
    } while (!(f0 == 0 && f1 == 1));
    return k;
}

static uint64_t A379646_ppp(uint64_t p, uint64_t e) {
    uint64_t r = A379646_pp(p);
    uint64_t i;
    for (i = 1; i < e; i++) r *= p;
    return r;
}

static uint64_t A379646_pisano(uint64_t n) {
    uint64_t temp = n, result = 1, p;
    if (n <= 1) return 1;
    for (p = 2; p * p <= temp; p++) {
        if (temp % p == 0) {
            uint64_t e = 0;
            while (temp % p == 0) { temp /= p; e++; }
            result = A379646_lcm(result, A379646_ppp(p, e));
        }
    }
    if (temp > 1) result = A379646_lcm(result, A379646_ppp(temp, 1));
    return result;
}

seq_t a(idx_t n) {
    uint64_t idx = (uint64_t)n;
    uint64_t row;
    for (row = 1;; row++) {
        /* compute row length */
        uint64_t len = 1, x = row;
        while (1) {
            uint64_t nx = A379646_pisano(x);
            if (nx == x) break;
            x = nx;
            len++;
        }
        if (idx <= len) {
            uint64_t y = row, i;
            for (i = 1; i < idx; i++) y = A379646_pisano(y);
            return (seq_t)y;
        }
        idx -= len;
    }
}
