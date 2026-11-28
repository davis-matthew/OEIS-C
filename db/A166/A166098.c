/*
 * A166098  Distinct values of A166040 in the order of appearance.
 * https://oeis.org/A166098
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   search. Scan m = 0, 1, 2, ... and compute A166040(m), the number
 *            of u in 1..2m+1 with Sum_{i=1..u} J(i,2m+1) = 0. Record each
 *            value the first time it appears; a(n) is the (n+1)-th distinct
 *            value found. For a fixed k, J(i,k) is completely multiplicative
 *            in i. A linear sieve gives J(i,k) = J(spf(i)...
 * Range:     u8 n <= 73, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/* SHARED_HELPER: Jacobi symbol (a|n) for odd n */
static int A166098_jacobi(uint64_t a, uint64_t n) {
    if (n == 0) return 0;
    a %= n;
    if (a == 0) return 0;
    int res = 1;
    while (a != 0) {
        while ((a & 1) == 0) {
            a >>= 1;
            uint64_t m8 = n & 7;
            if (m8 == 3 || m8 == 5) res = -res;
        }
        uint64_t t = a; a = n; n = t;
        if ((a & 3) == 3 && (n & 3) == 3) res = -res;
        a %= n;
    }
    return (n == 1) ? res : 0;
}

/* linear sieve: spf[i] = smallest prime factor, rest[i] = i / spf[i] */
static uint32_t *A166098_spf = NULL;
static uint32_t *A166098_rest = NULL;
static signed char *A166098_J = NULL;
static uint64_t A166098_lim = 0;

static void A166098_build_sieve(uint64_t L) {
    free(A166098_spf);
    free(A166098_rest);
    free(A166098_J);
    A166098_spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    A166098_rest = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    A166098_J = (signed char *)malloc((size_t)L + 2);
    uint32_t *primes = (uint32_t *)malloc(((size_t)L / 2 + 16) * sizeof(uint32_t));
    size_t np = 0;
    for (uint64_t i = 2; i <= L; ++i) {
        if (A166098_spf[i] == 0) {
            A166098_spf[i] = (uint32_t)i;
            A166098_rest[i] = 1;
            primes[np++] = (uint32_t)i;
        }
        uint32_t si = A166098_spf[i];
        for (size_t j = 0; j < np; ++j) {
            uint64_t p = primes[j];
            if (p > si || p * i > L) break;
            A166098_spf[p * i] = (uint32_t)p;
            A166098_rest[p * i] = (uint32_t)i;
        }
    }
    free(primes);
    A166098_lim = L;
}

static uint64_t A166098_A166040(uint64_t m) {
    uint64_t k = 2ULL * m + 1ULL;
    if (k <= 2) return 0;
    /* perfect square k: all symbols are 0 or 1, sum never returns to 0 */
    {
        uint64_t r = 0;
        while ((r + 1) * (r + 1) <= k) ++r;
        if (r * r == k) return 0;
    }
    if (k - 1 > A166098_lim) {
        uint64_t L = A166098_lim ? A166098_lim : 1024;
        while (L < k - 1) L *= 2;
        A166098_build_sieve(L);
    }
    const uint32_t *spf = A166098_spf;
    const uint32_t *rest = A166098_rest;
    signed char *J = A166098_J;
    J[1] = 1;
    int64_t sum = 1;
    uint64_t zeros = 0;
    for (uint64_t i = 2; i < k; ++i) {
        uint32_t r = rest[i];
        int v;
        if (r == 1) v = A166098_jacobi(i, k);
        else v = J[spf[i]] * J[r];
        J[i] = (signed char)v;
        sum += v;
        if (sum == 0) ++zeros;
    }
    return zeros;
}

static uint64_t *A166098_found = NULL;
static size_t A166098_nfound = 0, A166098_cap = 0;
static unsigned char *A166098_seen = NULL;
static size_t A166098_seencap = 0;
static uint64_t A166098_next = 0;

seq_t a(idx_t n)
{
    while (A166098_nfound <= (size_t)n) {
        uint64_t z = A166098_A166040(A166098_next++);
        if (z >= A166098_seencap) {
            size_t nc = A166098_seencap * 2;
            if (nc < (size_t)z + 1) nc = (size_t)z + 1;
            if (nc < 1024) nc = 1024;
            unsigned char *p = (unsigned char *)calloc(nc, 1);
            if (A166098_seen) {
                memcpy(p, A166098_seen, A166098_seencap);
                free(A166098_seen);
            }
            A166098_seen = p;
            A166098_seencap = nc;
        }
        if (!A166098_seen[z]) {
            A166098_seen[z] = 1;
            if (A166098_nfound == A166098_cap) {
                size_t nc = A166098_cap ? A166098_cap * 2 : 256;
                uint64_t *p = (uint64_t *)malloc(nc * sizeof(uint64_t));
                if (A166098_found) {
                    memcpy(p, A166098_found, A166098_nfound * sizeof(uint64_t));
                    free(A166098_found);
                }
                A166098_found = p;
                A166098_cap = nc;
            }
            A166098_found[A166098_nfound++] = z;
        }
    }
    return (seq_t)A166098_found[n];
}
