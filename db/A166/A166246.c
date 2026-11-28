/*
 * A166246  Primes representable as the sum of two rational cubes.
 * https://oeis.org/A166246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that p = 2, or p mod 9 in {4,7,8}, or
 *            (p mod 9 == 1 and p divides V_{(p-1)/3}(0)), where V_k is the
 *            Villegas-Zagier polynomial A166243 (computed mod p with its
 *            recurrence); found by a search over primes
 * Range:     u8 n <= 31, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A166246_isprime(uint64_t n) {
    uint64_t d;
    if (n < 2) return 0;
    if (n % 2 == 0) return n == 2;
    for (d = 3; d * d <= n; d += 2)
        if (n % d == 0) return 0;
    return 1;
}

/* is V_K(0) == 0 mod p, K=(p-1)/3 */
static int A166246_vz_zero(uint64_t p) {
    uint64_t K = (p - 1) / 3, n, j;
    uint64_t *c0 = (uint64_t *)calloc(2 * K + 3, sizeof(uint64_t));
    uint64_t *c1 = (uint64_t *)calloc(2 * K + 3, sizeof(uint64_t));
    uint64_t *r = (uint64_t *)calloc(2 * K + 3, sizeof(uint64_t));
    size_t len0 = 1, len1 = 1;
    int res;
    if (!c0 || !c1 || !r) { free(c0); free(c1); free(r); return 0; }
    c0[0] = 0;
    c1[0] = 1 % p;
    for (n = 0; n < K; n++) {
        size_t newlen = 2 * n + 3;
        uint64_t f2 = (16 * n + 3) % p;
        uint64_t f3 = (4 * n % p) * ((2 * n + p - 1) % p) % p;
        uint64_t *t;
        for (j = 0; j < newlen; j++) {
            uint64_t acc = 0, sub = 0;
            if (j + 1 < len1)
                sub = (sub + (uint64_t)(j + 1) % p * c1[j + 1]) % p;
            if (j >= 2 && j - 2 < len1) {
                sub = (sub + f2 * c1[j - 2]) % p;
                if (j >= 3)
                    acc = ((uint64_t)8 * ((j - 2) % p) % p) * c1[j - 2] % p;
            }
            if (j >= 1 && j - 1 < len0)
                sub = (sub + f3 * c0[j - 1]) % p;
            r[j] = (acc + p - sub) % p;
        }
        t = c0; c0 = c1; c1 = r; r = t;
        len0 = len1;
        len1 = newlen;
    }
    res = (c1[0] % p == 0);
    free(c0); free(c1); free(r);
    return res;
}

static int A166246_ok(uint64_t p) {
    uint64_t m;
    if (p == 2) return 1;
    m = p % 9;
    if (m == 4 || m == 7 || m == 8) return 1;
    if (m == 1) return A166246_vz_zero(p);
    return 0;
}

static uint64_t *A166246_terms = NULL;
static size_t A166246_cnt = 0, A166246_cap = 0;
static uint64_t A166246_next = 2;

seq_t a(idx_t n) {
    if (n < 1) return (seq_t)0;
    while (A166246_cnt < (size_t)n) {
        uint64_t p = A166246_next++;
        if (!A166246_isprime(p)) continue;
        if (!A166246_ok(p)) continue;
        if (A166246_cnt == A166246_cap) {
            A166246_cap = A166246_cap ? A166246_cap * 2 : 64;
            A166246_terms = (uint64_t *)realloc(A166246_terms, A166246_cap * sizeof(uint64_t));
        }
        A166246_terms[A166246_cnt++] = p;
    }
    return (seq_t)A166246_terms[n - 1];
}
