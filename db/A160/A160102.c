/*
 * A160102  Multiplicative function, one-to-one and onto the squarefree
 *          numbers.
 * https://oeis.org/A160102
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  mult, nonn
 * Formula:   a(n) multiplicative; for p^e with e = Sum 2^{i_j}, a(p^e) =
 *            Product_j prime(rank of p^(2^{i_j}) in A050376), i.e. a(n) =
 *            A019565(A052331(n)). Rank computed as pi(q) + pi(q^(1/2)) +
 *            pi(q^(1/4)) + ... via a sieve
 * Range:     u8 n <= 114, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t sv_lim = 0;
static uint32_t *sv_pi = NULL;     /* sv_pi[x] = number of primes <= x */
static uint64_t *sv_primes = NULL; /* list of primes <= sv_lim */
static uint64_t sv_cnt = 0;

static void sv_ensure(uint64_t L)
{
    if (L <= sv_lim && sv_pi) return;
    uint64_t nl = sv_lim * 2;
    if (nl < L) nl = L;
    if (nl < 1024) nl = 1024;
    uint8_t *comp = (uint8_t *)calloc((size_t)(nl + 1), 1);
    free(sv_pi);
    free(sv_primes);
    sv_pi = (uint32_t *)malloc((size_t)(nl + 1) * sizeof(uint32_t));
    sv_primes = (uint64_t *)malloc((size_t)(nl / 2 + 2) * sizeof(uint64_t));
    sv_cnt = 0;
    for (uint64_t i = 2; i * i <= nl; ++i)
        if (!comp[i])
            for (uint64_t j = i * i; j <= nl; j += i) comp[j] = 1;
    sv_pi[0] = 0;
    if (nl >= 1) sv_pi[1] = 0;
    for (uint64_t i = 2; i <= nl; ++i) {
        if (!comp[i]) sv_primes[sv_cnt++] = i;
        sv_pi[i] = (uint32_t)sv_cnt;
    }
    free(comp);
    sv_lim = nl;
}

static uint64_t fd_pi(uint64_t x)
{
    if (x < 2) return 0;
    sv_ensure(x);
    return sv_pi[x];
}

static uint64_t fd_nth_prime(uint64_t m)
{
    sv_ensure(1024);
    while (sv_cnt < m) sv_ensure(sv_lim * 2);
    return sv_primes[m - 1];
}

static uint64_t fd_isqrt(uint64_t x)
{
    uint64_t r = 0;
    while ((r + 1) * (r + 1) <= x) ++r;
    return r;
}

/* rank (1-based) of Fermi-Dirac prime q = p^(2^k) in A050376 */
static uint64_t fd_rank(uint64_t q)
{
    uint64_t rank = fd_pi(q);
    uint64_t r = q;
    while (r >= 4) {
        r = fd_isqrt(r);
        rank += fd_pi(r);
    }
    return rank;
}

static seq_t fd_term(uint64_t p, uint32_t e)
{
    seq_t res = 1;
    uint64_t q = p;
    while (e) {
        if (e & 1U)
            res *= (seq_t)fd_nth_prime(fd_rank(q));
        e >>= 1;
        if (e) q *= q;
    }
    return res;
}

seq_t a(idx_t n)
{
    seq_t result = 1;
    uint64_t t = (uint64_t)n;
    for (uint64_t p = 2; p * p <= t; ++p) {
        if (t % p == 0) {
            uint32_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            result *= fd_term(p, e);
        }
    }
    if (t > 1)
        result *= fd_term(t, 1);
    return result;
}
