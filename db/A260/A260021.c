/*
 * A260021  Solutions to phi(n) = phi(sigma(n)) that are not given by Theorem
 *          3 of Golomb's manuscript.
 * https://oeis.org/A260021
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with phi(sigma(k)) == phi(k) and k not of the form
 *            x*p, x in {2,3,8,9,15}, p prime > 5 with (p+1)/2 prime (search
 *            with sieves, extended on demand)
 * Range:     u8 n <= 5, u16 n <= 262, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static bool A354344_big(uint64_t p) {
    if (p <= 5) return false;
    return is_prime_u64(p) && is_prime_u64((p + 1) / 2);
}

static bool A354344_flag(uint64_t n) {
    static const unsigned xs[5] = {2, 3, 8, 9, 15};
    for (int i = 0; i < 5; i++) {
        if (n % xs[i] == 0 && A354344_big(n / xs[i])) return true;
    }
    return false;
}

static uint64_t A260021_phi(uint64_t m, const uint32_t *spf)
{
    uint64_t r = m;
    while (m > 1) {
        uint64_t p = spf[m] ? spf[m] : m;
        r = r / p * (p - 1);
        while (m % p == 0) m /= p;
    }
    return r;
}

static uint64_t *A260021_terms = 0;
static size_t A260021_cnt = 0;
static uint64_t A260021_limit = 0;

static void A260021_extend(void)
{
    uint64_t L = A260021_limit ? A260021_limit * 2 : (1u << 16);
    uint64_t *sig = (uint64_t *)calloc((size_t)(L + 1), sizeof(uint64_t));
    for (uint64_t d = 1; d <= L; d++)
        for (uint64_t m = d; m <= L; m += d) sig[m] += d;
    uint64_t M = 0;
    for (uint64_t i = 1; i <= L; i++) if (sig[i] > M) M = sig[i];
    uint32_t *spf = (uint32_t *)calloc((size_t)(M + 1), sizeof(uint32_t));
    for (uint64_t i = 2; i * i <= M; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i * i; j <= M; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    free(A260021_terms);
    A260021_terms = (uint64_t *)malloc(sizeof(uint64_t) * 1024);
    size_t cap = 1024;
    A260021_cnt = 0;
    for (uint64_t k = 1; k <= L; k++) {
        if (A260021_phi(sig[k], spf) == A260021_phi(k, spf) && !A354344_flag(k)) {
            if (A260021_cnt == cap) {
                cap *= 2;
                A260021_terms = (uint64_t *)realloc(A260021_terms, sizeof(uint64_t) * cap);
            }
            A260021_terms[A260021_cnt++] = k;
        }
    }
    free(sig);
    free(spf);
    A260021_limit = L;
}

seq_t a(idx_t n)
{
    while (A260021_cnt < (size_t)n) A260021_extend();
    return (seq_t)A260021_terms[(size_t)n - 1];
}
