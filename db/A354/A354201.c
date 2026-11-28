/*
 * A354201  Inverse prime map of A354200.
 * https://oeis.org/A354201
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(m) = prime(n) where prime(m) = A354200(n); a(m)=1 if prime(m)
 *            is 2 or 3 (no preimage), a(3)=2; otherwise the previous prime
 *            congruent to prime(m) mod 4. Computed by a sieve
 * Range:     u8 n <= 56, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *pl_primes = NULL;
static size_t pl_count = 0;
static uint64_t pl_limit = 0;

static void pl_ensure(size_t n)
{
    while (pl_count < n) {
        uint64_t lim = pl_limit < 64 ? 64 : pl_limit * 2;
        unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
        uint64_t i, j;
        size_t cnt = 0;
        uint64_t *pr;
        if (!comp) abort();
        for (i = 2; i * i <= lim; i++)
            if (!comp[i])
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) cnt++;
        pr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!pr) abort();
        cnt = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) pr[cnt++] = i;
        free(comp);
        free(pl_primes);
        pl_primes = pr;
        pl_count = cnt;
        pl_limit = lim;
    }
}

seq_t a(idx_t n)
{
    size_t m, i;
    uint64_t q;
    if (n < 1) return (seq_t)0;
    m = (size_t)n;
    pl_ensure(m);
    q = pl_primes[m - 1];
    if (q == 2 || q == 3) return (seq_t)1;
    if (q == 5) return (seq_t)2;
    for (i = m - 1; i-- > 0; ) {
        if ((pl_primes[i] & 3) == (q & 3)) return (seq_t)pl_primes[i];
    }
    return (seq_t)0;
}
