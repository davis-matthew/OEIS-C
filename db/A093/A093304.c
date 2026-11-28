/*
 * A093304  a(n) = A000071(n+1) + A000079(n-1) - A092176(n-1).
 * https://oeis.org/A093304
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = A000071(n+1) + A000079(n-1) - A092176(n-1), where
 *            A000071(m) = Fibonacci(m) - 1, A000079(m) = 2^m, A092176(m) =
 *            A067076(m) + 2^(m-1) for m >= 1 with A092176(0) = 0, and
 *            A067076(m) = (p-3)/2 for p the m-th odd prime
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static seq_t A093304_fib(idx_t n)
{
    seq_t f0 = 0, f1 = 1;
    idx_t i;
    for (i = 0; i < n; i++) {
        seq_t t = f0 + f1;
        f0 = f1;
        f1 = t;
    }
    return f0;
}

static seq_t A093304_pow2(idx_t n)
{
    seq_t r = 1;
    idx_t i;
    for (i = 0; i < n; i++) r *= 2;
    return r;
}

static seq_t A093304_A067076(idx_t m)
{
    idx_t count = 0;
    uint64_t k = 0;
    if (m == 0) return 0;
    for (;;) {
        uint64_t cand = 3 + 2 * k;
        if (is_prime_u64(cand)) {
            count++;
            if (count == m) return (seq_t)k;
        }
        k++;
    }
}

seq_t a(idx_t n)
{
    if (n <= 1) return 1;
    /* n >= 2: F(n+1) - 1 + 2^(n-2) - A067076(n-1) */
    seq_t pos = A093304_fib(n + 1) + A093304_pow2(n - 2);
    return pos - 1 - A093304_A067076(n - 1);
}
