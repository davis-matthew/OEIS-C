/*
 * A163750  a(n) = (n-th even nonprime mod n-th prime).
 * https://oeis.org/A163750
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A163300(n) mod A000040(n), where A163300(1) = 0 and
 *            A163300(n) = 2n for n >= 2; A000040(n) is the n-th prime found
 *            by a sieve
 * Range:     u8 n <= 127, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a163750_primes = NULL;
static size_t a163750_count = 0;
static uint64_t a163750_limit = 0;

static void a163750_ensure(idx_t n)
{
    while ((idx_t)a163750_count < n) {
        uint64_t lim = a163750_limit < 64 ? 64 : a163750_limit * 2;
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
        free(a163750_primes);
        a163750_primes = pr;
        a163750_count = cnt;
        a163750_limit = lim;
    }
}

seq_t a(idx_t n)
{
    uint64_t p, e;
    if (n < 1)
        return (seq_t)0;
    if (n == 1)
        return (seq_t)0;
    a163750_ensure(n);
    if ((idx_t)a163750_count < n)
        return (seq_t)0;
    p = a163750_primes[n - 1];
    e = (uint64_t)n * 2;
    return (seq_t)(e % p);
}
