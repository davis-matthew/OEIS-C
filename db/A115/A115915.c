/*
 * A115915  Numbers k such that k + phi(k) is a brilliant number (A078972).
 * https://oeis.org/A115915
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th k such that k + phi(k) is a brilliant number
 *            (A078972); found by sieve (spf) with doubling limit
 * Range:     u8 n <= 12, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static int A115915_digits(uint64_t x)
{
    int d = 0;
    while (x) { d++; x /= 10; }
    return d;
}

static void A115915_build(uint64_t L, uint64_t **out, size_t *cnt)
{
    uint64_t M = 2 * L + 2;
    uint32_t *spf = (uint32_t *)calloc((size_t)M + 1, sizeof(uint32_t));
    uint64_t *res = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L + 1));
    size_t c = 0;
    uint64_t i, j;
    if (!spf || !res) abort();
    for (i = 2; i <= M; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= M; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (uint64_t k = 1; k <= L; k++) {
        uint64_t ph = k, t = k;
        while (t > 1) {
            uint64_t p = spf[t];
            while (t % p == 0) t /= p;
            ph = ph / p * (p - 1);
        }
        uint64_t m = k + ph;
        if (m < 4) continue;
        uint64_t p = spf[m];
        uint64_t q = m / p;
        if (q < 2 || spf[q] != q) continue;
        if (A115915_digits(p) != A115915_digits(q)) continue;
        res[c++] = k;
    }
    free(spf);
    *out = res;
    *cnt = c;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t tcount = 0;
    static uint64_t L = 2048;
    if (n < 1) return (seq_t)0;
    while (tcount < (size_t)n) {
        if (terms) { free(terms); terms = NULL; tcount = 0; L *= 2; }
        A115915_build(L, &terms, &tcount);
    }
    return (seq_t)terms[n - 1];
}
