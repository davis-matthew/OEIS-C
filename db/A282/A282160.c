/*
 * A282160  Least k > 1 such that k*n is not a totient number.
 * https://oeis.org/A282160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k > 1 such that k n is not a value of phi; tested by
 *            an exact inverse-totient recursion
 * Range:     u8 n <= 119, u16 n <= 6719, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-24)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

/* Exact inverse totient: m = prod p^e has phi(m) = prod p^(e-1) (p-1), so
   the solutions of phi(m) = N are found by choosing, over primes p with
   (p-1) | N in increasing order, the factors p^(e-1)(p-1) that multiply to
   N. Counted by recursion; no table limit (the old code sieved phi up to a
   fixed bound and missed the largest m, which can exceed 4N by far). */
#include <stdint.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t *INV_p = NULL;   /* primes p with (p-1) | N, increasing */
static size_t INV_np = 0;

static int INV_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}


/* divisors of m = k N from the factorization of N (kept between calls) and
   of k (trial division) */
static uint64_t FD_N = 0, FD_np[64];
static int FD_ne[64], FD_nn = 0;
static uint64_t *FD_d = NULL;
static size_t FD_dn = 0, FD_dcap = 0;

static void FD_fac(uint64_t x, uint64_t *pr, int *ex, int *cnt)
{
    uint64_t q;
    *cnt = 0;
    for (q = 2; q * q <= x; q += (q == 2 ? 1 : 2))
        if (x % q == 0) {
            int e = 0;
            while (x % q == 0) { x /= q; e++; }
            pr[*cnt] = q; ex[(*cnt)++] = e;
        }
    if (x > 1) { pr[*cnt] = x; ex[(*cnt)++] = 1; }
}

static void FD_push(uint64_t d)
{
    if (FD_dn == FD_dcap) {
        FD_dcap = FD_dcap ? 2 * FD_dcap : 1024;
        FD_d = (uint64_t *)realloc(FD_d, FD_dcap * sizeof(uint64_t));
        if (!FD_d) exit(EXIT_FAILURE);
    }
    FD_d[FD_dn++] = d;
}

static void FD_divisors(uint64_t N, uint64_t k)
{
    uint64_t pr[128], kp[64];
    int ex[128], ke[64], c, kc, i, j;
    if (N != FD_N) { FD_fac(N, FD_np, FD_ne, &FD_nn); FD_N = N; }
    FD_fac(k, kp, ke, &kc);
    c = FD_nn;
    for (i = 0; i < c; i++) { pr[i] = FD_np[i]; ex[i] = FD_ne[i]; }
    for (j = 0; j < kc; j++) {
        for (i = 0; i < c; i++) if (pr[i] == kp[j]) { ex[i] += ke[j]; break; }
        if (i == c) { pr[c] = kp[j]; ex[c++] = ke[j]; }
    }
    FD_dn = 0;
    FD_push(1);
    for (i = 0; i < c; i++) {
        size_t old = FD_dn, t;
        uint64_t pw = 1;
        int e;
        for (e = 1; e <= ex[i]; e++) {
            pw *= pr[i];
            for (t = 0; t < old; t++) FD_push(FD_d[t] * pw);
        }
    }
}

static void INV_primes(uint64_t N, uint64_t k)
{
    size_t i;
    FD_divisors(N, k);
    INV_np = 0;
    free(INV_p);
    INV_p = (uint64_t *)malloc((FD_dn + 1) * sizeof(uint64_t));
    if (!INV_p) exit(EXIT_FAILURE);
    for (i = 0; i < FD_dn; i++)
        if (is_prime_u64(FD_d[i] + 1)) INV_p[INV_np++] = FD_d[i] + 1;
    qsort(INV_p, INV_np, sizeof(uint64_t), INV_cmp);
}

/* can N be written as a product of p^(e-1)(p-1) over distinct primes
   INV_p[i..], in increasing order (m = 1 for the empty product)? */
static int INV_exists(uint64_t N, size_t i)
{
    if (N == 1) return 1;
    for (; i < INV_np; i++) {
        uint64_t p = INV_p[i], f = p - 1;
        if (f > N) break;
        if (N % f) continue;
        for (;;) {
            if (INV_exists(N / f, i + 1)) return 1;
            if ((N / f) % p) break;
            f *= p;
        }
    }
    return 0;
}


/* a(n) = least k > 1 with k n not a totient, tested exactly by the
   inverse-totient recursion (the old totient test missed values, e.g. it
   called 23302*5760 a nontotient; a(5760) = 63439) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, k;
    for (k = 2; ; k++) {
        uint64_t m = k * N;
        if (m > 1 && m % 2) return (seq_t)k;          /* odd > 1: never a totient */
        if (is_prime_u64(m + 1)) continue;          /* phi(m+1) = m */
        INV_primes(N, k);
        if (!INV_exists(m, 0)) return (seq_t)k;
    }
}
