/*
 * A115913  Numbers k such that prime(k) - k is a brilliant number (A078972).
 * https://oeis.org/A115913
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = k-th number k such that prime(k) - k is a brilliant
 *            number (A078972); computed by sieve + trial division search
 * Range:     u8 n <= 26, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>

static int A115913_digits(uint64_t x)
{
    int d = 0;
    while (x) { d++; x /= 10; }
    return d;
}

static int A115913_isprime(uint64_t x)
{
    if (x < 2) return 0;
    for (uint64_t d = 2; d * d <= x; d++)
        if (x % d == 0) return 0;
    return 1;
}

static int A115913_brilliant(uint64_t m)
{
    if (m < 4) return 0;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            uint64_t q = m / d;
            if (!A115913_isprime(d) || !A115913_isprime(q)) return 0;
            return A115913_digits(d) == A115913_digits(q);
        }
    }
    return 0;
}

seq_t a(idx_t n)
{
    static uint64_t *res = NULL;
    static size_t cnt = 0;
    static uint64_t limit = 1u << 16;
    static int built = 0;

    if (n < 1) return (seq_t)0;

    while (!built || cnt < (size_t)n) {
        if (built) limit *= 2;
        built = 1;
        char *comp = (char *)calloc(limit + 1, 1);
        if (!comp) abort();
        for (uint64_t p = 2; p * p <= limit; p++)
            if (!comp[p])
                for (uint64_t m = p * p; m <= limit; m += p) comp[m] = 1;
        free(res);
        size_t cap = 64;
        res = (uint64_t *)malloc(cap * sizeof(uint64_t));
        if (!res) abort();
        cnt = 0;
        uint64_t k = 0;
        for (uint64_t p = 2; p <= limit; p++) {
            if (comp[p]) continue;
            k++;
            if (A115913_brilliant(p - k)) {
                if (cnt == cap) {
                    cap *= 2;
                    res = (uint64_t *)realloc(res, cap * sizeof(uint64_t));
                    if (!res) abort();
                }
                res[cnt++] = k;
            }
        }
        free(comp);
    }
    return (seq_t)res[n - 1];
}
