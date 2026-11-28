/*
 * A302024  Permutation of natural numbers mapping "Fermi-Dirac factorization"
 *          to ordinary factorization: a(1) = 1, a(2*A300841(n)) = 2*a(n),
 *          a(A300841(n)) = A003961(a(n)).
 * https://oeis.org/A302024
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005940(1+A052331(n)); the bits of A052331(n) are ranks
 *            of the Fermi-Dirac primes p^(2^k) dividing n, and the k-th set
 *            bit (0-based) at rank r multiplies the result by prime(r-k)
 * Range:     u8 n <= 124, u16 n <= 21640, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32768 terms through n = 32768 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/nth_prime.h"

static uint32_t *fd_pi = NULL;
static uint64_t fd_lim = 0;

static void fd_build(uint64_t limit)
{
    if (limit <= fd_lim) return;
    if (limit < 100) limit = 100;
    free(fd_pi);
    uint8_t *c = (uint8_t *)calloc(limit + 1, 1);
    fd_pi = (uint32_t *)malloc((limit + 1) * sizeof(uint32_t));
    for (uint64_t i = 2; i * i <= limit; i++)
        if (!c[i])
            for (uint64_t j = i * i; j <= limit; j += i) c[j] = 1;
    uint32_t cnt = 0;
    fd_pi[0] = 0;
    if (limit >= 1) fd_pi[1] = 0;
    for (uint64_t i = 2; i <= limit; i++) {
        if (!c[i]) cnt++;
        fd_pi[i] = cnt;
    }
    free(c);
    fd_lim = limit;
}

static uint64_t fd_isqrt(uint64_t x)
{
    uint64_t r = 0, b = (uint64_t)1 << 62;
    while (b > x) b >>= 2;
    while (b) {
        if (x >= r + b) { x -= r + b; r = (r >> 1) + b; }
        else r >>= 1;
        b >>= 2;
    }
    return r;
}

/* rank of v in A050376 (number of Fermi-Dirac primes <= v) */
static uint64_t fd_rank(uint64_t v)
{
    uint64_t cnt = 0, r = v;
    while (r >= 2) {
        cnt += fd_pi[r];
        r = fd_isqrt(r);
    }
    return cnt;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (m == 1) return (seq_t)1;
    fd_build(m);

    uint64_t ranks[128];
    int nr = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            uint64_t v = p;
            while (e) {
                if (e & 1) ranks[nr++] = fd_rank(v);
                e >>= 1;
                if (e) v = v * v;
            }
        }
    }
    if (m > 1) ranks[nr++] = fd_rank(m);

    for (int i = 1; i < nr; i++) {
        uint64_t key = ranks[i];
        int j = i - 1;
        while (j >= 0 && ranks[j] > key) { ranks[j + 1] = ranks[j]; j--; }
        ranks[j + 1] = key;
    }

    seq_t result = 1;
    for (int k = 0; k < nr; k++) {
        result *= (seq_t)nth_prime(ranks[k] - (uint64_t)k);
    }
    return result;
}
