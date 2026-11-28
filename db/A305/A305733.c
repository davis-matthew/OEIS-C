/*
 * A305733  Heinz numbers of irreducible integer partitions. Nonprime numbers
 *          whose prime indices have a common divisor > 1 or such that
 *          A181819(n) is already in the sequence.
 * https://oeis.org/A305733
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over n = 1, 2, 3, ...: n is a term iff n = 1, or n is not
 *            prime and either gcd of the prime indices of n is > 1 or
 *            A181819(n) (prime shadow, Product prime(e_i)) is itself a term
 *            (checked recursively)
 * Range:     u8 n <= 39, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   factor_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/factor_u64.h"

static uint64_t *A305733_pr = NULL;
static size_t A305733_psz = 0, A305733_pcap = 0;
static uint64_t A305733_pcand = 2;

/* extend the prime table until it holds at least k primes and covers limit */
static void A305733_extend(size_t k, uint64_t limit)
{
    while (A305733_psz < k ||
           A305733_psz == 0 || A305733_pr[A305733_psz - 1] < limit) {
        uint64_t p = A305733_pcand;
        bool ok = true;
        for (size_t i = 0; i < A305733_psz; ++i) {
            uint64_t q = A305733_pr[i];
            if (q * q > p) break;
            if (p % q == 0) { ok = false; break; }
        }
        A305733_pcand = (p == 2) ? 3 : p + 2;
        if (!ok) continue;
        if (A305733_psz == A305733_pcap) {
            A305733_pcap = A305733_pcap ? A305733_pcap * 2 : 1024;
            A305733_pr = (uint64_t *)realloc(A305733_pr,
                                             A305733_pcap * sizeof(uint64_t));
            if (!A305733_pr) abort();
        }
        A305733_pr[A305733_psz++] = p;
    }
}

static uint64_t A305733_nth_prime(uint64_t k)
{
    A305733_extend((size_t)k, 2);
    return A305733_pr[k - 1];
}

/* index of prime p (p must be prime) */
static uint64_t A305733_prime_index(uint64_t p)
{
    A305733_extend(1, p);
    size_t lo = 0, hi = A305733_psz - 1;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A305733_pr[mid] < p) lo = mid + 1; else hi = mid;
    }
    return (uint64_t)lo + 1;
}

static uint64_t A305733_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static bool A305733_member(uint64_t n)
{
    for (;;) {
        if (n == 1) return true;
        uint64_t pr[64], ex[64];
        size_t cnt = 0;
        factor_u64(n, pr, ex, &cnt);
        if (cnt == 1 && ex[0] == 1) return false; /* prime */
        uint64_t g = 0;
        for (size_t i = 0; i < cnt; ++i)
            g = A305733_gcd(g, A305733_prime_index(pr[i]));
        if (g > 1) return true;
        uint64_t sh = 1;
        for (size_t i = 0; i < cnt; ++i)
            sh *= A305733_nth_prime(ex[i]);
        n = sh;
    }
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t cand = 1;
    while (cnt < (size_t)n) {
        if (A305733_member(cand)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
                if (!terms) abort();
            }
            terms[cnt++] = cand;
        }
        ++cand;
    }
    return (seq_t)terms[(size_t)n - 1];
}
