/*
 * A336558  Numbers k such that A336456(n) is not equal to Product_{p^e|n}
 *          A336456(p^e). Here each p^e is the maximal power of prime p that
 *          divides k, and A336456(n) = A335915(sigma(sigma(n))).
 * https://oeis.org/A336558
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A336456(k) != Product_{p^e||k}
 *            A336456(p^e); found by a linear search over k, with A336456(m) =
 *            A335915(sigma(sigma(m)))
 * Range:     u8 n <= 96, u16 n <= 25000, u32 n <= 25000, u64 n <= 25000,
 *            u128 n <= 25000, big any n
 * Validated: full, pass, 25000 terms through n = 25000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A336558_sigma(uint64_t n)
{
    uint64_t res = 1;
    for (uint64_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            uint64_t term = 1, pw = 1;
            while (n % p == 0) {
                n /= p;
                pw *= p;
                term += pw;
            }
            res *= term;
        }
    }
    if (n > 1) res *= (n + 1);
    return res;
}

static seq_t A336558_f(uint64_t m)
{
    uint64_t s = A336558_sigma(A336558_sigma(m));
    seq_t result = 1;
    for (uint64_t p = 2; p * p <= s; ++p) {
        if (s % p == 0) {
            uint64_t v = p * p - 1;
            while ((v & 1) == 0) v >>= 1;
            while (s % p == 0) {
                s /= p;
                if (p != 2) result *= (seq_t)v;
            }
        }
    }
    if (s > 1 && s != 2) {
        uint64_t v = s * s - 1;
        while ((v & 1) == 0) v >>= 1;
        result *= (seq_t)v;
    }
    return result;
}

static bool A336558_test(uint64_t k)
{
    uint64_t m = k;
    int nprimes = 0;
    seq_t prod = 1;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            uint64_t pe = 1;
            while (m % p == 0) {
                m /= p;
                pe *= p;
            }
            ++nprimes;
            prod *= A336558_f(pe);
        }
    }
    if (m > 1) {
        ++nprimes;
        prod *= A336558_f(m);
    }
    if (nprimes < 2) return false;
    return A336558_f(k) != prod;
}

static uint64_t *A336558_terms = 0;
static size_t A336558_cnt = 0, A336558_cap = 0;
static uint64_t A336558_next = 2;

seq_t a(idx_t n)
{
    while (A336558_cnt < (size_t)n) {
        if (A336558_test(A336558_next)) {
            if (A336558_cnt == A336558_cap) {
                A336558_cap = A336558_cap ? A336558_cap * 2 : 1024;
                A336558_terms = (uint64_t *)realloc(A336558_terms, A336558_cap * sizeof(uint64_t));
            }
            A336558_terms[A336558_cnt++] = A336558_next;
        }
        ++A336558_next;
    }
    return (seq_t)A336558_terms[n - 1];
}
