/*
 * A154273  Primes of the form: nonprime(prime(n)) + n.
 * https://oeis.org/A154273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime of the form A141468(A000040(k)) + k, k >= 1,
 *            where A141468 = 0 followed by the nonprimes; found by sieving
 *            nonprimes and scanning k in increasing order
 * Range:     u8 n <= 8, u16 n <= 46, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static uint64_t *a154273_res = NULL;
static size_t a154273_cnt = 0;
static uint64_t a154273_lim = 0;

static void a154273_build(uint64_t lim)
{
    unsigned char *comp = (unsigned char *)calloc((size_t)lim + 1, 1);
    uint64_t *pr, *np;
    uint64_t *res;
    size_t npc = 0, nnp = 0, rc = 0, i, k;
    uint64_t x, j;
    if (!comp) return;
    comp[0] = 1; comp[1] = 1;
    for (x = 2; x * x <= lim; x++)
        if (!comp[x])
            for (j = x * x; j <= lim; j += x) comp[j] = 1;
    pr = (uint64_t *)malloc((lim + 1) * sizeof(uint64_t));
    np = (uint64_t *)malloc((lim + 2) * sizeof(uint64_t));
    res = (uint64_t *)malloc((lim + 1) * sizeof(uint64_t));
    if (!pr || !np || !res) { free(comp); free(pr); free(np); free(res); return; }
    np[nnp++] = 0;                 /* A141468(1) = 0 */
    for (x = 1; x <= lim; x++) {
        if (!comp[x] && x >= 2) pr[npc++] = x;
        else np[nnp++] = x;        /* np[m-1] = A141468(m) */
    }
    for (i = 0; i < npc; i++) {
        k = (size_t)pr[i];         /* prime(i+1) */
        if (k > nnp) break;
        {
            uint64_t v = np[k - 1] + (uint64_t)(i + 1);
            if (is_prime((idx_t)v)) res[rc++] = v;
        }
    }
    free(comp); free(pr); free(np);
    free(a154273_res);
    a154273_res = res;
    a154273_cnt = rc;
    a154273_lim = lim;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while ((idx_t)a154273_cnt < n) {
        uint64_t lim = a154273_lim < 1024 ? 1024 : a154273_lim * 2;
        a154273_build(lim);
        if (a154273_lim != lim) return (seq_t)0;
    }
    return (seq_t)a154273_res[n - 1];
}
