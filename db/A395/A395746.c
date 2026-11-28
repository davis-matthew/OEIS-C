/*
 * A395746  Numbers m such that A265388(m) = A007947(m*(2*m-1)).
 * https://oeis.org/A395746
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = n-th m with A265388(m) = A007947(m*(2m-1)); search over
 *            m, testing that 2m-1 is a prime power, m is a power of 2 if
 *            even, and every odd prime p | m has 2m = p^i + p^j
 * Range:     u8 n <= 28, u16 n <= 226, u32 n <= 226, u64 n <= 226,
 *            u128 n <= 226, big any n
 * Validated: full, pass, 226 terms through n = 226 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static bool A395746_check(uint64_t m)
{
    if (m < 2) return false;
    uint64_t twom = 2 * m;
    uint64_t q = twom - 1;

    /* 2m-1 must be a prime power */
    uint64_t t = q;
    uint64_t sp = 0;
    for (uint64_t p = 3; p <= t / p; p += 2) {
        if (t % p == 0) { sp = p; break; }
    }
    if (sp == 0) {
        /* q is prime (or 1, impossible for m>=2) */
    } else {
        while (t % sp == 0) t /= sp;
        if (t != 1) return false;
    }

    /* factor 2 */
    if ((m & 1) == 0) {
        if ((m & (m - 1)) != 0) return false;
    }

    /* odd primes of m */
    uint64_t r = m;
    while ((r & 1) == 0) r >>= 1;
    for (uint64_t p = 3; r > 1; p += 2) {
        if (p > r / p) p = r;
        if (r % p == 0) {
            while (r % p == 0) r /= p;
            /* need p^i + p^j == 2m, i <= j */
            bool found = false;
            uint64_t pi = 1;
            while (pi <= twom && !found) {
                uint64_t pj = pi;
                while (pj <= twom) {
                    if (pi + pj == twom) { found = true; break; }
                    if (pj > twom / p) break;
                    pj *= p;
                }
                if (pi > twom / p) break;
                pi *= p;
            }
            if (!found) return false;
        }
    }
    return true;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_m = 2;

    while (cnt < (size_t)n) {
        if (A395746_check(next_m)) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
            }
            terms[cnt++] = next_m;
        }
        next_m++;
    }
    return (seq_t)terms[n - 1];
}
