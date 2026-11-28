/*
 * A249017  Records in A055460 (number of primes dividing the squarefree part
 *          of n!).
 * https://oeis.org/A249017
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (strict new maximum) of A055460(m), the
 *            number of primes with odd exponent in m!; computed by an
 *            incremental sieve over m (parities toggled via
 *            smallest-prime-factor factorization of m)
 * Range:     u8 n <= 203, u16 n <= 46760, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint32_t *A249017_rec = NULL;
static size_t A249017_nrec = 0;

static void A249017_build(size_t limit)
{
    uint32_t *spf = (uint32_t *)calloc(limit + 1, sizeof(uint32_t));
    unsigned char *par = (unsigned char *)calloc(limit + 1, 1);
    uint32_t *rec = (uint32_t *)malloc((limit + 1) * sizeof(uint32_t));
    if (!spf || !par || !rec) {
        free(spf); free(par); free(rec);
        return;
    }
    for (size_t i = 2; i <= limit; ++i) {
        if (spf[i] == 0) {
            for (size_t j = i; j <= limit; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    long long cnt = 0, best = -1;
    size_t nr = 0;
    for (size_t m = 1; m <= limit; ++m) {
        size_t x = m;
        while (x > 1) {
            uint32_t p = spf[x];
            int e = 0;
            while (x % p == 0) { x /= p; ++e; }
            if (e & 1) {
                if (par[p]) { par[p] = 0; --cnt; }
                else { par[p] = 1; ++cnt; }
            }
        }
        if (cnt > best) {
            best = cnt;
            rec[nr++] = (uint32_t)cnt;
        }
    }
    free(spf);
    free(par);
    free(A249017_rec);
    A249017_rec = rec;
    A249017_nrec = nr;
}

seq_t a(idx_t n)
{
    size_t limit = 1u << 16;
    while (A249017_nrec < (size_t)n) {
        size_t before = A249017_nrec;
        A249017_build(limit);
        if (A249017_nrec == before && A249017_nrec < (size_t)n && A249017_rec == NULL)
            return (seq_t)0;
        limit *= 2;
    }
    return (seq_t)A249017_rec[n - 1];
}
