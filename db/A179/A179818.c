/*
 * A179818  Primes in A179816.
 * https://oeis.org/A179818
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th prime among A179816(k), k >= 0, where A179816(k) =
 *            sum of primes p with 10k <= p <= 10(k+1); computed by sieve and
 *            trial-division primality test
 * Range:     u8 n <= 9, u16 n <= 50, u32 n <= 50, u64 n <= 50, u128 n <= 50,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 50 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static bool A179818_isprime(uint64_t s) {
    if (s < 2) return false;
    if (s % 2 == 0) return s == 2;
    for (uint64_t d = 3; d * d <= s; d += 2)
        if (s % d == 0) return false;
    return true;
}

seq_t a(idx_t n) {
    static unsigned char *sv = NULL;
    static uint64_t L = 0;
    static uint64_t *res = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t k = 0;

    while (cnt <= (size_t)n) {
        if (10 * k + 10 > L) {
            uint64_t nl = L * 2;
            if (nl < 1000) nl = 1000;
            if (sv) free(sv);
            sv = (unsigned char *)malloc((size_t)nl + 1);
            for (uint64_t i = 0; i <= nl; i++) sv[i] = 1;
            sv[0] = 0;
            sv[1] = 0;
            for (uint64_t i = 2; i * i <= nl; i++)
                if (sv[i])
                    for (uint64_t j = i * i; j <= nl; j += i) sv[j] = 0;
            L = nl;
            continue;
        }
        uint64_t sum = 0;
        for (uint64_t p = 10 * k; p <= 10 * k + 10; p++)
            if (sv[p]) sum += p;
        if (A179818_isprime(sum)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                res = (uint64_t *)realloc(res, cap * sizeof(uint64_t));
            }
            res[cnt++] = sum;
        }
        k++;
    }
    return (seq_t)res[n];
}
