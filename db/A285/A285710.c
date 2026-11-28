/*
 * A285710  Numbers n for which A000010(n) = A285699(n); positions of zeros in
 *          A285709.
 * https://oeis.org/A285710
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m with A000010(m) = A285699(m); computed by a
 *            sieve-like search over m (a(1)=1), testing that k = m - phi(m)
 *            has rad(k) | m and that no larger k < m has rad(k) | m
 * Range:     u8 n <= 79, u16 n <= 6670, u32 n <= 6672, u64 n <= 6672,
 *            u128 n <= 6672, big any n
 * Validated: full, pass, 6672 terms through n = 6672 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *oeisA285710_terms = 0;
static uint64_t oeisA285710_cnt = 0, oeisA285710_cap = 0, oeisA285710_next = 1;

static bool oeisA285710_test(uint64_t m)
{
    if (m == 1) return true;
    uint64_t primes[32];
    int pc = 0;
    uint64_t t = m, phi = m;
    for (uint64_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            primes[pc++] = p;
            phi -= phi / p;
            while (t % p == 0) t /= p;
        }
    }
    if (t > 1) { primes[pc++] = t; phi -= phi / t; }

    uint64_t k0 = m - phi;
    for (uint64_t k = m - 1; k >= k0 && k > 0; --k) {
        uint64_t v = k;
        for (int i = 0; i < pc && v > 1; ++i) {
            uint64_t q = primes[i];
            while (v % q == 0) v /= q;
        }
        if (v == 1) return k == k0;
    }
    return false;
}

seq_t a(idx_t n)
{
    while (oeisA285710_cnt < (uint64_t)n) {
        uint64_t m = oeisA285710_next++;
        if (oeisA285710_test(m)) {
            if (oeisA285710_cnt == oeisA285710_cap) {
                oeisA285710_cap = oeisA285710_cap ? oeisA285710_cap * 2 : 1024;
                oeisA285710_terms = (uint64_t *)realloc(oeisA285710_terms, oeisA285710_cap * sizeof(uint64_t));
            }
            oeisA285710_terms[oeisA285710_cnt++] = m;
        }
    }
    return (seq_t)oeisA285710_terms[n - 1];
}
