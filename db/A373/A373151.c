/*
 * A373151  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A083345(i) = A083345(j) and A373145(i) = A373145(j), for all i,
 *          j >= 1.
 * https://oeis.org/A373151
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A083345(n), A373145(n)]; computed by memoized first-occurrence
 *            numbering of the pairs
 * Range:     u8 n <= 446, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>

static uint64_t A373151_gcd(uint64_t x, uint64_t y) {
    while (y != 0) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t A373151_mulmod(uint64_t x, uint64_t y, uint64_t m) {
    return (uint64_t)(((unsigned __int128)x * (unsigned __int128)y) % (unsigned __int128)m);
}

static uint64_t *A373151_primes = NULL;
static size_t A373151_pcnt = 0;
static uint64_t A373151_plimit = 0;

static void A373151_sieve(uint64_t limit) {
    if (limit <= A373151_plimit) return;
    if (limit < 2 * A373151_plimit) limit = 2 * A373151_plimit;
    if (limit < 100) limit = 100;
    char *comp = (char *)calloc((size_t)limit + 1, 1);
    free(A373151_primes);
    A373151_primes = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)limit / 2 + 2));
    A373151_pcnt = 0;
    for (uint64_t i = 2; i <= limit; i++) {
        if (!comp[i]) {
            A373151_primes[A373151_pcnt++] = i;
            for (uint64_t j = i * i; j <= limit; j += i) comp[j] = 1;
        }
    }
    free(comp);
    A373151_plimit = limit;
}

static void A373151_pair(uint64_t m, uint64_t *x, uint64_t *y) {
    if (m <= 1) { *x = 0; *y = 0; return; }
    uint64_t facs[64], exps[64];
    size_t fcnt = 0;
    uint64_t rem = m;
    for (uint64_t p = 2; p * p <= rem; p++) {
        if (rem % p == 0) {
            uint64_t e = 0;
            while (rem % p == 0) { rem /= p; e++; }
            facs[fcnt] = p; exps[fcnt] = e; fcnt++;
        }
    }
    if (rem > 1) { facs[fcnt] = rem; exps[fcnt] = 1; fcnt++; }

    uint64_t D = 0;
    for (size_t i = 0; i < fcnt; i++) D += (m / facs[i]) * exps[i];

    *x = D / A373151_gcd(m, D);

    uint64_t plog = 0, prod = 1 % D;
    size_t k = 0;
    for (size_t i = 0; i < A373151_pcnt && k < fcnt; i++) {
        uint64_t q = A373151_primes[i];
        if (facs[k] == q) {
            plog = (plog + A373151_mulmod(exps[k] % D, prod, D)) % D;
            k++;
        }
        prod = A373151_mulmod(prod, q % D, D);
    }
    *y = A373151_gcd(D, plog);
}

static uint64_t *A373151_ids = NULL;
static uint64_t A373151_done = 0, A373151_cap = 0;
static uint64_t *A373151_pa = NULL, *A373151_pb = NULL;
static uint64_t A373151_dn = 0, A373151_dcap = 0;

seq_t a(idx_t n) {
    uint64_t N = (uint64_t)n;
    if (N > A373151_done) {
        A373151_sieve(N + 2);
        if (N + 1 > A373151_cap) {
            uint64_t nc = N + 1;
            if (nc < 2 * A373151_cap) nc = 2 * A373151_cap;
            A373151_ids = (uint64_t *)realloc(A373151_ids, sizeof(uint64_t) * nc);
            A373151_cap = nc;
        }
        for (uint64_t m = A373151_done + 1; m <= N; m++) {
            uint64_t x, y;
            A373151_pair(m, &x, &y);
            uint64_t id = 0;
            for (uint64_t i = 0; i < A373151_dn; i++) {
                if (A373151_pa[i] == x && A373151_pb[i] == y) { id = i + 1; break; }
            }
            if (id == 0) {
                if (A373151_dn == A373151_dcap) {
                    A373151_dcap = A373151_dcap ? 2 * A373151_dcap : 256;
                    A373151_pa = (uint64_t *)realloc(A373151_pa, sizeof(uint64_t) * A373151_dcap);
                    A373151_pb = (uint64_t *)realloc(A373151_pb, sizeof(uint64_t) * A373151_dcap);
                }
                A373151_pa[A373151_dn] = x;
                A373151_pb[A373151_dn] = y;
                A373151_dn++;
                id = A373151_dn;
            }
            A373151_ids[m] = id;
        }
        A373151_done = N;
    }
    return (seq_t)A373151_ids[N];
}
