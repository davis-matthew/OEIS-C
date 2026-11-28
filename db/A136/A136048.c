/*
 * A136048  Semiprime terms in A136047.
 * https://oeis.org/A136048
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- scan A136047(k) = A136047(k-1) + (k if k even, k^2 if
 *            k odd), A136047(1) = 1, and keep the terms that are semiprimes
 *            (bigomega = 2)
 * Range:     u8 n <= 1, u16 n <= 16, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 34 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t A136048_mulmod(uint64_t a, uint64_t b, uint64_t m)
{
    return (uint64_t)(((unsigned __int128)a * b) % m);
}

static uint64_t A136048_powmod(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e)
    {
        if (e & 1) r = A136048_mulmod(r, b, m);
        b = A136048_mulmod(b, b, m);
        e >>= 1;
    }
    return r;
}

/* deterministic Miller-Rabin for 64-bit */
static bool A136048_is_prime(uint64_t n)
{
    static const uint64_t bases[12] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    if (n < 2) return false;
    for (int i = 0; i < 12; ++i)
    {
        if (n == bases[i]) return true;
        if (n % bases[i] == 0) return false;
    }
    uint64_t d = n - 1;
    int s = 0;
    while ((d & 1) == 0) { d >>= 1; ++s; }
    for (int i = 0; i < 12; ++i)
    {
        uint64_t x = A136048_powmod(bases[i], d, n);
        if (x == 1 || x == n - 1) continue;
        bool comp = true;
        for (int r = 1; r < s; ++r)
        {
            x = A136048_mulmod(x, x, n);
            if (x == n - 1) { comp = false; break; }
        }
        if (comp) return false;
    }
    return true;
}

static bool A136048_is_semiprime(uint64_t v)
{
    if (v < 4) return false;
    /* trial divide by p with p^3 <= v */
    uint64_t p = 2;
    while ((unsigned __int128)p * p * p <= v)
    {
        if (v % p == 0) return A136048_is_prime(v / p);
        p = (p == 2) ? 3 : p + 2;
    }
    /* no factor <= cbrt(v): v is prime or a product of two primes */
    return !A136048_is_prime(v);
}

static uint64_t *A136048_terms = 0;
static uint64_t A136048_cnt = 0, A136048_cap = 0;
static uint64_t A136048_k = 1;      /* last scanned index in A136047 */
static uint64_t A136048_val = 1;    /* A136047(A136048_k) */

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A136048_cnt < (uint64_t)n)
    {
        A136048_k++;
        uint64_t k = A136048_k;
        if ((k & 1) == 0) A136048_val += k;
        else A136048_val += k * k;
        if (A136048_is_semiprime(A136048_val))
        {
            if (A136048_cnt == A136048_cap)
            {
                A136048_cap = A136048_cap ? A136048_cap * 2 : 64;
                A136048_terms = (uint64_t *)realloc(A136048_terms, A136048_cap * sizeof(uint64_t));
            }
            A136048_terms[A136048_cnt++] = A136048_val;
        }
    }
    return (seq_t)A136048_terms[n - 1];
}
