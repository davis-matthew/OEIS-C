/*
 * A050660  Numbers n such that number of primes produced according to rules
 *          stipulated in Honaker's A048853 is 9.
 * https://oeis.org/A050660
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th number k such that A048853(k) = 9, where A048853(k)
 *            is the number of primes (other than k) obtained by changing one
 *            decimal digit of k; found by a incremental search with
 *            memoization
 * Range:     u8 n <= 14, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t A050660_count(uint64_t m)
{
    uint64_t top = 1;
    while (top <= m / 10) top *= 10;
    int cnt = 0;
    for (uint64_t p = 1; p <= top; p *= 10) {
        int dig = (int)((m / p) % 10);
        uint64_t base = m - (uint64_t)dig * p;
        for (int nd = 0; nd <= 9; ++nd) {
            if (nd == dig) continue;
            if (p == top && nd == 0 && m >= 10) continue;
            if (is_prime_u64(base + (uint64_t)nd * p)) ++cnt;
        }
        if (p > UINT64_MAX / 10) break;
    }
    return (uint64_t)cnt;
}

#define A050660_CAP 100000
static uint64_t A050660_terms[A050660_CAP];
static size_t A050660_found = 0;
static uint64_t A050660_next = 1;

seq_t a(idx_t n)
{
    while (A050660_found < n && A050660_found < A050660_CAP) {
        uint64_t m = A050660_next++;
        if (A050660_count(m) == 9) A050660_terms[A050660_found++] = m;
    }
    if (n <= A050660_CAP) return (seq_t)A050660_terms[n - 1];
    /* beyond cache: continue search without storing */
    uint64_t k = A050660_CAP;
    uint64_t m = A050660_terms[A050660_CAP - 1];
    while (k < n) {
        ++m;
        if (A050660_count(m) == 9) ++k;
    }
    return (seq_t)m;
}
