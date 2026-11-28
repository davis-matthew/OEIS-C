/*
 * A195504  Product of numbers up to n-1 used as divisors in A008336(n), n >=
 *          2; a(1) = 1.
 * https://oeis.org/A195504
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sqrt((n-1)!/A008336(n)) = product of the k < n (k >= 1)
 *            used as divisors in A008336; computed by simulating A008336 on
 *            prime exponent vectors
 * Range:     u8 n <= 12, u16 n <= 18, u32 n <= 28, u64 n <= 44, u128 n <= 72,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    size_t m = (size_t)n;
    int *ea = (int *)calloc(m + 1, sizeof(int));  /* exponents of current A008336 term */
    int *ed = (int *)calloc(m + 1, sizeof(int));  /* exponents of product of divisors */
    if (!ea || !ed) abort();
    for (size_t k = 1; k < m; ++k) {
        size_t x = k;
        int divides = 1;
        /* check divisibility */
        for (size_t p = 2; p * p <= x || x > 1; ++p) {
            if (p * p > x) p = x;
            int e = 0;
            while (x % p == 0) { x /= p; ++e; }
            if (e > 0 && ea[p] < e) { divides = 0; break; }
            if (x == 1) break;
        }
        x = k;
        for (size_t p = 2; x > 1; ++p) {
            if (p * p > x) p = x;
            int e = 0;
            while (x % p == 0) { x /= p; ++e; }
            if (e > 0) {
                if (divides) { ea[p] -= e; ed[p] += e; }
                else ea[p] += e;
            }
        }
    }
    seq_t r = (seq_t)1;
    for (size_t p = 2; p <= m; ++p) {
        for (int e = 0; e < ed[p]; ++e) r *= (seq_t)p;
    }
    free(ea);
    free(ed);
    return r;
}
