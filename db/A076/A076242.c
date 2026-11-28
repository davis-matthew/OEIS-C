/*
 * A076242  Remainder when 3rd order prime A038580(n) is divided by n-th
 *          prime=A000040(n).
 * https://oeis.org/A076242
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, less
 * Formula:   a(n) = A038580(n) mod prime(n), where A038580(n) =
 *            prime(prime(prime(n))); computed with a sieve of Eratosthenes
 * Range:     u8 n <= 60, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *a076242_pr = NULL;
static size_t a076242_cnt = 0;
static uint64_t a076242_lim = 0;

static void a076242_ensure(uint64_t need)
{
    while ((uint64_t)a076242_cnt < need) {
        uint64_t lim = a076242_lim < 64 ? 64 : a076242_lim * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t cnt = 0;
        uint64_t *p;
        if (!comp) abort();
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i)
                    comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) cnt++;
        p = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!p) abort();
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) p[cnt++] = i;
        free(comp);
        free(a076242_pr);
        a076242_pr = p;
        a076242_cnt = cnt;
        a076242_lim = lim;
    }
}

seq_t a(idx_t n)
{
    uint64_t p1, p2, p3;
    if (n < 1) return (seq_t)0;
    a076242_ensure((uint64_t)n);
    p1 = a076242_pr[n - 1];
    a076242_ensure(p1);
    p2 = a076242_pr[p1 - 1];
    a076242_ensure(p2);
    p3 = a076242_pr[p2 - 1];
    return (seq_t)(p3 % p1);
}
