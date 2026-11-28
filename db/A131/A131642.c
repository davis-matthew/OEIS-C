/*
 * A131642  a(n) = A001223(n) if the number A001223(n) appears the first time
 *          in A001223, a(n) = 1 otherwise.
 * https://oeis.org/A131642
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = g(n) if g(n) = prime(n+1)-prime(n) does not equal g(k)
 *            for any k < n, else 1; computed by a sieve and a scan of earlier
 *            gaps
 * Range:     u8 n <= 89, u16 n <= 89, u32 n <= 89, u64 n <= 89, u128 n <= 89,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 89 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a131642_primes = NULL;
static size_t a131642_count = 0;
static uint64_t a131642_limit = 0;

static void a131642_build(size_t need)
{
    uint64_t lim = a131642_limit ? a131642_limit : 1024;
    while (a131642_count < need) {
        if (a131642_limit) lim = a131642_limit * 2;
        unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
        if (!comp) return;
        memset(comp, 0, (size_t)lim + 1);
        size_t cnt = 0;
        uint64_t i, j;
        for (i = 2; i <= lim; i++) {
            if (!comp[i]) {
                cnt++;
                if (i * i <= lim)
                    for (j = i * i; j <= lim; j += i) comp[j] = 1;
            }
        }
        uint64_t *arr = (uint64_t *)malloc(cnt * sizeof(uint64_t));
        if (!arr) { free(comp); return; }
        size_t k = 0;
        for (i = 2; i <= lim; i++)
            if (!comp[i]) arr[k++] = i;
        free(comp);
        free(a131642_primes);
        a131642_primes = arr;
        a131642_count = cnt;
        a131642_limit = lim;
    }
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t need = (size_t)n + 1;
    if (a131642_count < need) a131642_build(need);
    if (a131642_count < need) return (seq_t)0;
    uint64_t g = a131642_primes[n] - a131642_primes[n - 1];
    size_t k;
    for (k = 1; k < (size_t)n; k++) {
        if (a131642_primes[k] - a131642_primes[k - 1] == g)
            return (seq_t)1;
    }
    return (seq_t)g;
}
