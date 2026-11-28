/*
 * A316267  FDH numbers of strict integer partitions of prime numbers with a
 *          prime number of prime parts.
 * https://oeis.org/A316267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m whose FDH partition (exponents of m in
 *            binary give distinct Fermi-Dirac primes f(y_i)) has all y_i
 *            prime, a prime number of parts, and prime sum; found by sieve
 *            search
 * Range:     u8 n <= 5, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *fdh_terms = NULL;
static size_t fdh_cnt = 0;
static size_t fdh_cap = 0;
static uint64_t fdh_limit = 0;

static bool fdh_isprime(uint64_t x) {
    if (x < 2) return false;
    if (x < 4) return true;
    if (x % 2 == 0) return false;
    for (uint64_t d = 3; d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static void fdh_build(uint64_t L) {
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *rank = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
    for (uint64_t i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (uint64_t p = 2; p <= L; p++) {
        if (spf[p] != p) continue;
        uint64_t v = p;
        while (v <= L) {
            mark[v] = 1;
            if (v > 4000000000ULL) break;
            v = v * v;
        }
    }
    uint32_t c = 0;
    for (uint64_t v = 2; v <= L; v++) {
        if (mark[v]) c++;
        rank[v] = c;
    }
    fdh_cnt = 0;
    for (uint64_t m = 2; m <= L; m++) {
        uint64_t x = m;
        uint64_t sum = 0, cnt = 0;
        bool ok = true;
        while (x > 1 && ok) {
            uint64_t p = spf[x];
            unsigned e = 0;
            while (x % p == 0) { x /= p; e++; }
            uint64_t v = p;
            while (e) {
                if (e & 1) {
                    uint64_t r = rank[v];
                    if (!fdh_isprime(r)) { ok = false; break; }
                    sum += r;
                    cnt++;
                }
                e >>= 1;
                if (e) v = v * v;
            }
        }
        if (!ok) continue;
        if (!fdh_isprime(cnt) || !fdh_isprime(sum)) continue;
        if (fdh_cnt == fdh_cap) {
            fdh_cap = fdh_cap ? fdh_cap * 2 : 256;
            fdh_terms = (uint64_t *)realloc(fdh_terms, fdh_cap * sizeof(uint64_t));
        }
        fdh_terms[fdh_cnt++] = m;
    }
    fdh_limit = L;
    free(spf);
    free(rank);
    free(mark);
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (fdh_limit == 0) fdh_build(1u << 14);
    while (fdh_cnt < (size_t)n) fdh_build(fdh_limit * 2);
    return (seq_t)fdh_terms[(size_t)n - 1];
}
