/*
 * A353574  a(n) = A342002(n) / gcd(A342002(n), A342002(A276154(n))).
 * https://oeis.org/A353574
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy, look
 * Formula:   a(n) = A342002(n) / gcd(A342002(n), A342002(A276154(n)))
 * Range:     u8 n <= 39, u16 n <= 2559, u32 n <= 11550, u64 n <= 11550,
 *            u128 n <= 11550, big any n
 * Validated: full, pass, 11550 terms through n = 11550 (2026-11-26)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/gcd.h"

static const unsigned A353574_primes[] = {
    2u, 3u, 5u, 7u, 11u, 13u, 17u, 19u, 23u, 29u,
    31u, 37u, 41u, 43u, 47u, 53u, 59u, 61u, 67u, 71u,
    73u, 79u, 83u, 89u, 97u, 101u, 103u, 107u, 109u, 113u
};
#define A353574_PC (sizeof(A353574_primes)/sizeof(A353574_primes[0]))

static seq_t A342002_a(idx_t n)
{
    if (n == 0) return 0;
    idx_t tmp = n;
    seq_t rad = 1;
    unsigned digits[64] = {0};
    size_t idx = 0;
    while (tmp > 0 || idx == 0) {
        if (idx >= A353574_PC) break;
        unsigned p = A353574_primes[idx];
        unsigned d = (unsigned)(tmp % p);
        digits[idx] = d;
        tmp = tmp / p;
        if (d > 0) rad *= (seq_t)p;
        ++idx;
    }
    seq_t result = 0;
    for (size_t j = 0; j < idx; ++j) {
        unsigned d = digits[j];
        if (d == 0) continue;
        result += (rad / (seq_t)A353574_primes[j]) * (seq_t)d;
    }
    return result;
}

/* shift primorial-base representation left by one digit */
static idx_t A276154_a(idx_t n)
{
    idx_t tmp = n;
    idx_t res = 0;
    idx_t P = 1; /* P_{k+1} after multiplying by p_k */
    size_t k = 0;
    while (tmp > 0 && k < A353574_PC) {
        idx_t p = (idx_t)A353574_primes[k];
        idx_t d = tmp % p;
        tmp /= p;
        P *= p;
        res += d * P;
        ++k;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t x = A342002_a(n);
    seq_t y = A342002_a(A276154_a(n));
    seq_t g = gcd(x, y);
    if (g == 0) return 0;
    return x / g;
}
