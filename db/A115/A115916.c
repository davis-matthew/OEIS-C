/*
 * A115916  Numbers k such that sigma(k) + phi(k) is a brilliant number
 *          (A078972).
 * https://oeis.org/A115916
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that sigma(k)+phi(k) is a brilliant number
 *            (A078972); found by incremental search with trial-division
 *            factoring
 * Range:     u8 n <= 8, u16 n <= 21, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static int A115916_digits(uint64_t x)
{
    int d = 0;
    while (x) { ++d; x /= 10; }
    return d;
}

static int A115916_brilliant(uint64_t s)
{
    if (s < 4) return 0;
    uint64_t p = 0;
    for (uint64_t d = 2; d * d <= s; ++d) {
        if (s % d == 0) { p = d; break; }
    }
    if (p == 0) return 0;
    uint64_t q = s / p;
    for (uint64_t d = p; d * d <= q; ++d) {
        if (q % d == 0) return 0;
    }
    return A115916_digits(p) == A115916_digits(q);
}

static uint64_t A115916_sigma_phi(uint64_t k)
{
    uint64_t sg = 1, ph = 1, m = k;
    for (uint64_t p = 2; p * p <= m; ++p) {
        if (m % p == 0) {
            uint64_t pw = 1, sum = 1;
            int first = 1;
            while (m % p == 0) {
                m /= p;
                pw *= p;
                sum += pw;
                if (first) { ph *= (p - 1); first = 0; }
                else ph *= p;
            }
            sg *= sum;
        }
    }
    if (m > 1) {
        sg *= (m + 1);
        ph *= (m - 1);
    }
    return sg + ph;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_k = 1;

    if (n < 1) return (seq_t)0;
    while (cnt < (size_t)n) {
        uint64_t k = next_k++;
        if (A115916_brilliant(A115916_sigma_phi(k))) {
            if (cnt == cap) {
                size_t nc = cap ? cap * 2 : 64;
                uint64_t *t = (uint64_t *)realloc(terms, nc * sizeof(uint64_t));
                if (!t) abort();
                terms = t;
                cap = nc;
            }
            terms[cnt++] = k;
        }
    }
    return (seq_t)terms[n - 1];
}
