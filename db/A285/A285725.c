/*
 * A285725  a(1) = 0; for n > 1, a(n) = A252735(n) - A000035(n).
 * https://oeis.org/A285725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 0; for n > 1, a(n) = A252735(n) - A000035(n), where
 *            A252735(1) = 0, A252735(2n) = A252735(n), A252735(2n+1) = 1 +
 *            A252735(A064989(2n+1))
 * Range:     u8 n <= 1626, u16 n <= 8192, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A064989_prev_prime(uint64_t n)
{
    uint64_t p = n - 1;
    for (;; --p) {
        if (is_prime((idx_t)p)) return p;
    }
}

static uint64_t A064989_u64(uint64_t n)
{
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    uint64_t result = 1;
    factor_u64(n, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        uint64_t b = A064989_prev_prime(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) result *= b;
    }
    return result;
}

static uint64_t A252735_count(uint64_t m)
{
    uint64_t count = 0;
    while (m > 1) {
        if ((m & 1) == 0) {
            m >>= 1;
        } else {
            ++count;
            m = A064989_u64(m);
        }
    }
    return count;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m < 2) return (seq_t)0;
    return (seq_t)(A252735_count(m) - (m & 1));
}
