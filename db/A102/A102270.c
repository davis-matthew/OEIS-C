/*
 * A102270  2-class number of Q(sqrt(-21p)) as p runs through primes in
 *          A102269.
 * https://oeis.org/A102270
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2-part of the class number h(-21p), where p = A102269(n);
 *            computed by counting reduced forms
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include "../utils/is_prime_u64.h"

static uint64_t A102270_nth_p(uint64_t n) {
    static const uint64_t res[3] = {43, 67, 79};
    uint64_t cnt = 0, k = 0;
    for (;;) {
        for (int i = 0; i < 3; i++) {
            uint64_t c = 84 * k + res[i];
            if (is_prime_u64(c)) {
                cnt++;
                if (cnt == n) return c;
            }
        }
        k++;
    }
}

static uint64_t A102270_classnum(uint64_t N) {
    /* number of reduced forms of discriminant -N, N odd, N = 3 mod 4 */
    uint64_t h = 0;
    for (uint64_t b = 1; 3 * b * b <= N; b += 2) {
        uint64_t m = b * b + N;
        for (uint64_t a = b; 4 * a * a <= m; a++) {
            if (m % (4 * a) != 0) continue;
            uint64_t c = m / (4 * a);
            if (c < a) continue;
            h += (b == a || a == c) ? 1 : 2;
        }
    }
    return h;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    uint64_t p = A102270_nth_p((uint64_t)n);
    uint64_t h = A102270_classnum(21 * p);
    return (seq_t)(h & (~h + 1));
}
