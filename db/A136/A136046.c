/*
 * A136046  Bisection of A138543.
 * https://oeis.org/A136046
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n} (-1)^k*binomial(2*n,
 *            k)*A005558(k)*A001405(2*n-k)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 8, u64 n <= 15, u128 n <= 19,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 19 (2026-11-21)
 * Helpers:   binomial, gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/binomial.h"
#include "../utils/gcd_u64.h"

static seq_t A005558_a(idx_t n) {
    if (n == 0) {
        return 1;
    }
    seq_t term1 = binomial(n + 1, (n + 1) / 2) * binomial(n, n / 2);
    seq_t term2 = binomial(n + 1, n / 2) * binomial(n, (n - 1) / 2);
    return term1 - term2;
}

static seq_t A001405_a(idx_t n) {
    idx_t k = n / 2;
    idx_t base = n - k;
    seq_t result = 1;
    idx_t i;
    for (i = 1; i <= k; i++) {
        uint64_t num = (uint64_t)(base + i);
        uint64_t den = (uint64_t)i;
        uint64_t g = gcd_u64(num, den);
        num /= g;
        den /= g;
        result = (result / (seq_t)den) * (seq_t)num;
    }
    return result;
}

seq_t a(idx_t n) {
    idx_t m = 2 * n;
    seq_t pos = 0, neg = 0;
    seq_t c = 1; /* C(m, k) */
    idx_t k;
    for (k = 0; k <= m; k++) {
        seq_t term = c * A005558_a(k) * A001405_a(m - k);
        if (k & 1) {
            neg += term;
        } else {
            pos += term;
        }
        if (k < m) {
            c = c * (seq_t)(m - k) / (seq_t)(k + 1);
        }
    }
    return pos - neg;
}
