/*
 * A050670  Primes p such that number of primes produced according to rules
 *          stipulated in Honaker's A048853 is 8.
 * https://oeis.org/A050670
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search: a(n) = n-th prime p such that A048853(p) = 8, i.e.
 *            exactly 8 primes (other than p) arise from changing one decimal
 *            digit of p without creating a leading zero
 * Range:     u8 n <= 5, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static int A050670_count(uint64_t p)
{
    uint8_t digs[20];
    int d = 0;
    uint64_t t = p;
    while (t > 0) { digs[d++] = (uint8_t)(t % 10); t /= 10; }
    /* digs[0] is least significant */
    int count = 0;
    uint64_t place = 1;
    for (int pos = 0; pos < d; ++pos) {
        int orig = digs[pos];
        for (int nd = 0; nd <= 9; ++nd) {
            if (nd == orig) continue;
            if (pos == d - 1 && nd == 0) continue;
            uint64_t cand = p - (uint64_t)orig * place + (uint64_t)nd * place;
            if (is_prime_u64(cand)) ++count;
        }
        place *= 10;
    }
    return count;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t found = 0;
    static size_t cap = 0;
    static uint64_t next = 2;
    if (n < 1) return (seq_t)0;
    while ((idx_t)found < n) {
        uint64_t p = next++;
        if (is_prime_u64(p) && A050670_count(p) == 8) {
            if (found == cap) {
                size_t nc = cap ? cap * 2 : 256;
                uint64_t *nt = (uint64_t *)realloc(terms, nc * sizeof(uint64_t));
                if (!nt) return (seq_t)0;
                terms = nt;
                cap = nc;
            }
            terms[found++] = p;
        }
    }
    return (seq_t)terms[n - 1];
}
