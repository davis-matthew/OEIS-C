/*
 * A242036  Smallest k such that in the interval [1,k] in A242033 all odd
 *          primes <= prime(n) are present.
 * https://oeis.org/A242036
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest k such that every odd prime <= prime(n) occurs
 *            among A242033(1..k); computed by scanning A242033
 * Range:     u8 n <= 10, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static idx_t A242036_lpf(idx_t n)
{
    if (n % 2 == 0) return 2;
    for (idx_t i = 3; i <= n / i; i += 2)
        if (n % i == 0) return i;
    return n;
}

static idx_t *A242036_cache = NULL;
static size_t A242036_cap = 0;
static idx_t  A242036_len = 0;
static idx_t  A242036_next = 10;

static idx_t A242036_term(idx_t n)
{
    while (A242036_len < n) {
        idx_t m = A242036_next;
        idx_t l1 = A242036_lpf(m - 1);
        idx_t l2 = A242036_lpf(m - 3);
        if (l1 < l2) {
            if ((size_t)A242036_len == A242036_cap) {
                size_t nc = A242036_cap ? A242036_cap * 2 : 64;
                idx_t *t = (idx_t *)realloc(A242036_cache, nc * sizeof(idx_t));
                if (!t) abort();
                A242036_cache = t;
                A242036_cap = nc;
            }
            A242036_cache[A242036_len++] = l1;
        }
        A242036_next += 2;
    }
    return A242036_cache[n - 1];
}

static idx_t A242036_nth_prime(idx_t n)
{
    idx_t c = 0, p = 1;
    while (c < n) {
        p++;
        bool pr = true;
        for (idx_t d = 2; d * d <= p; d++)
            if (p % d == 0) { pr = false; break; }
        if (pr) c++;
    }
    return p;
}

seq_t a(idx_t n)
{
    if (n < 2) return (seq_t)0;
    idx_t p = A242036_nth_prime(n);
    unsigned char *seen = (unsigned char *)calloc((size_t)p + 1, 1);
    if (!seen) abort();
    idx_t remaining = n - 1;  /* odd primes <= prime(n) */
    idx_t i = 0;
    while (remaining > 0) {
        i++;
        idx_t v = A242036_term(i);
        if (v >= 3 && v <= p && (v & 1) && !seen[v]) {
            seen[v] = 1;
            remaining--;
        }
    }
    free(seen);
    return (seq_t)i;
}
