/*
 * A331299  a(n) = min(n, A241909(n)).
 * https://oeis.org/A331299
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min(n, A241909(n)); A241909 is computed from the
 *            prime-index factorization of n, with the product capped at n to
 *            avoid overflow
 * Range:     u8 n <= 255, u16 n <= 65535, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   factor_u64, nth_prime, prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/prime_pi.h"
#include "../utils/nth_prime.h"

/* r *= base^exp, returns false if the result would exceed cap (base >= 2). */
static bool A331299_mulpow(seq_t *r, seq_t base, idx_t exp, seq_t cap)
{
    for (idx_t e = 0; e < exp; ++e) {
        if (*r > cap / base) return false;
        *r = *r * base;
    }
    return true;
}

seq_t a(idx_t n)
{
    if (n <= (idx_t)1) return (seq_t)1;
    seq_t cap = (seq_t)n;

    uint64_t pr[64], ex[64];
    size_t cnt = 0;
    factor_u64((uint64_t)n, pr, ex, &cnt);

    idx_t indices[128];
    size_t total = 0;
    for (size_t i = 0; i < cnt; ++i) {
        idx_t pi = (idx_t)prime_pi(pr[i]);
        for (uint64_t e = 0; e < ex[i]; ++e) indices[total++] = pi;
    }

    seq_t result = (seq_t)1;
    if (total == 1) {
        if (!A331299_mulpow(&result, (seq_t)2, indices[0], cap)) return cap;
        return result;
    }

    for (size_t j = 0; j < total; ++j) {
        seq_t p = (seq_t)nth_prime((idx_t)(j + 1));
        idx_t exp;
        if (j == 0) exp = indices[0] - 1;
        else if (j == total - 1) exp = 1 + indices[j] - indices[j - 1];
        else exp = indices[j] - indices[j - 1];
        if (!A331299_mulpow(&result, p, exp, cap)) return cap;
    }
    return result < cap ? result : cap;
}
