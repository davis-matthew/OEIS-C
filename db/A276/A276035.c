/*
 * A276035  Least k such that n divides phi(k^k) (k > 0).
 * https://oeis.org/A276035
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > 0 such that n divides phi(k^k) = k^(k-1) *
 *            (k/rad(k)) * prod_{p|k} (p-1), searched from k = 1 upward
 * Range:     u8 n <= 256, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

/* ------------------------------------------------------------------ */
/* Small‑prime‑factor sieve (spf[i] = smallest prime factor of i, 0 for 1). */
/* The sieve is expanded automatically as needed. */
static idx_t *spf = NULL;
static idx_t  spf_limit = 0;

static void build_spf(idx_t limit)
{
    if (limit <= spf_limit) return;
    void *p = realloc(spf, (limit + 1) * sizeof(idx_t));
    if (!p) exit(1);
    spf = (idx_t *)p;
    for (idx_t i = 0; i <= limit; ++i) spf[i] = 0;
    spf[0] = 0; spf[1] = 1;
    for (idx_t i = 2; i <= limit; ++i) {
        if (spf[i] == 0) {                      /* i is prime */
            spf[i] = i;
            if (i > limit / i) continue;        /* avoid overflow on i*i */
            for (idx_t j = i * i; j <= limit; j += i)
                if (spf[j] == 0) spf[j] = i;
        }
    }
    spf_limit = limit;
}

/* ------------------------------------------------------------------ */
/* Arithmetic mod n (n < 2^64): every residue fits in 64 bits, so this is
   done in uint64_t with 128-bit products whatever seq_t is (the seq_t
   double-and-add version was too slow under big). */
static inline uint64_t mul_mod(uint64_t a, uint64_t b, uint64_t mod)
{
    return (uint64_t)((unsigned __int128)a * b % mod);
}

static uint64_t pow_mod(uint64_t base, uint64_t exp, uint64_t mod)
{
    uint64_t result = 1 % mod, b = base % mod;
    while (exp) {
        if (exp & 1) result = mul_mod(result, b, mod);
        b = mul_mod(b, b, mod);
        exp >>= 1;
    }
    return result;
}

/* ------------------------------------------------------------------ */
/* Public function: a(n) returns the sequence value for index n >= 1. */
seq_t a(idx_t n)
{
    if (n == 0) return 0;           /* undefined, but keep safe */
    if (n == 1) return 1;           /* a(1) = 1 by definition */

    /* Ensure trial division up to n. */
    build_spf(n);

    for (idx_t k = 1; k <= n; ++k) {          /* k > 0 */
        uint64_t mod_phi = pow_mod((uint64_t)k, (uint64_t)k - 1, (uint64_t)n);

        /* phi(k^k) = k^(k-1) * (k / rad(k)) * prod_{p | k} (p - 1): multiply
           by (p-1) and by p^(e-1) for each p^e || k (the old code left out
           k / rad(k), so it was wrong for k not squarefree: phi(4^4) = 128) */
        idx_t tmp = k;
        uint64_t prod = 1 % (uint64_t)n;
        while (tmp > 1) {
            idx_t p = spf[tmp];
            prod = mul_mod(prod, (uint64_t)(p - 1), (uint64_t)n);
            tmp /= p;
            while (tmp % p == 0) {
                prod = mul_mod(prod, (uint64_t)p, (uint64_t)n);
                tmp /= p;
            }
        }

        uint64_t phi_kk = mul_mod(mod_phi, prod, (uint64_t)n);
        if (phi_kk == 0) return (seq_t)k;   /* first suitable k found */
    }

    /* The loop must always terminate because k = n works. */
    return (seq_t)n;
}
