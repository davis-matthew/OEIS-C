/*
 * A324180  SumXOR variant of A297168.
 * https://oeis.org/A324180
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = XOR of A297112(d) over proper divisors d of n (d < n);
 *            A297112 via its recurrence
 * Range:     u8 n <= 45, u16 n <= 117, u32 n <= 273, u64 n <= 625,
 *            u128 n <= 1453, big any n
 * Validated: full, pass, 4096 terms through n = 4096 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static idx_t A297112_prev_prime(idx_t n)
{
    idx_t p = n - 1;
    for (;; --p) {
        if (is_prime(p)) return p;
    }
}

static idx_t A297112_A064989(idx_t n)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);
    idx_t result = 1;
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        idx_t base = A297112_prev_prime((idx_t)pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) result *= base;
    }
    return result;
}

static seq_t A297112_a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    if (n == 2) return (seq_t)1;
    if ((n & 3) == 0) return (seq_t)2 * A297112_a(n / 2);
    if ((n & 3) == 2) return A297112_a(n / 2);
    return (seq_t)2 * A297112_a(A297112_A064989(n));
}

seq_t a(idx_t n)
{
    seq_t r = (seq_t)0;
    for (idx_t i = 1; i * i <= n; ++i) {
        if (n % i != 0) continue;
        idx_t j = n / i;
        if (i < n) r ^= A297112_a(i);
        if (j != i && j < n) r ^= A297112_a(j);
    }
    return r;
}
