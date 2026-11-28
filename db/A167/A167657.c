/*
 * A167657  Product of n-th block of identical consecutive values of A000720.
 * https://oeis.org/A167657
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(1) = 0; a(n) = (n-1)^(prime(n)-prime(n-1)) for n >= 2, where
 *            prime(k) = A000040(k)
 * Range:     u8 n <= 4, u16 n <= 9, u32 n <= 24, u64 n <= 30, u128 n <= 154,
 *            big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *A000040_primes = NULL;
static size_t A000040_count = 0;
static uint64_t A000040_limit = 0;

static void A000040_ensure(idx_t n)
{
    while ((idx_t)A000040_count < n) {
        uint64_t lim = A000040_limit < 64 ? 64 : A000040_limit * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t cnt = 0;
        uint64_t *pr;
        if (!comp)
            return;
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i])
                cnt++;
        pr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!pr) {
            free(comp);
            return;
        }
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i])
                pr[cnt++] = i;
        free(comp);
        free(A000040_primes);
        A000040_primes = pr;
        A000040_count = cnt;
        A000040_limit = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)0;
    A000040_ensure(n);
    if ((idx_t)A000040_count < n)
        return (seq_t)0;
    uint64_t len = A000040_primes[n - 1] - A000040_primes[n - 2];
    seq_t base = (seq_t)(n - 1);
    seq_t r = (seq_t)1;
    for (uint64_t i = 0; i < len; i++)
        r *= base;
    return r;
}
