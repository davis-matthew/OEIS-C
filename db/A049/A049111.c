/*
 * A049111  Number of divisors of A005237(n).
 * https://oeis.org/A049111
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of divisors of A005237(n), where A005237 lists k
 *            with d(k) = d(k+1); computed by a divisor-count sieve search,
 *            then trial division
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static uint64_t *a049111_terms = NULL;
static size_t a049111_nterms = 0;
static size_t a049111_cap = 0;
static uint64_t a049111_scanned = 0;
static uint64_t a049111_limit = 0;

static void a049111_push(uint64_t k) {
    if (a049111_nterms == a049111_cap) {
        size_t nc = a049111_cap ? a049111_cap * 2 : 1024;
        a049111_terms = (uint64_t *)realloc(a049111_terms, nc * sizeof(uint64_t));
        a049111_cap = nc;
    }
    a049111_terms[a049111_nterms++] = k;
}

static void a049111_extend(void) {
    uint64_t L = a049111_limit ? a049111_limit * 2 : 4096;
    uint32_t *d = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t i, j, k;
    for (i = 1; i <= L; i++)
        for (j = i; j <= L; j += i)
            d[j]++;
    for (k = a049111_scanned + 1; k + 1 <= L; k++)
        if (d[k] == d[k + 1])
            a049111_push(k);
    a049111_scanned = L - 1;
    a049111_limit = L;
    free(d);
}

static uint64_t a049111_ndiv(uint64_t m) {
    uint64_t res = 1, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            res *= (e + 1);
        }
    }
    if (m > 1) res *= 2;
    return res;
}

seq_t a(idx_t n) {
    while ((idx_t)a049111_nterms < n)
        a049111_extend();
    return (seq_t)a049111_ndiv(a049111_terms[n - 1]);
}
