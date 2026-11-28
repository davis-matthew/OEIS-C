/*
 * A387173  First differences of A067175.
 * https://oeis.org/A387173
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A067175(n+1) - A067175(n), where A067175(k) =
 *            floor(Sum_{j=1..k} log10(prime(j))) + 1
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <math.h>

static uint32_t *A387173_dig = NULL;
static size_t A387173_cnt = 0; /* number of valid entries: indices 0..cnt-1 */

static void A387173_build(size_t m)
{
    /* build digit counts for indices 0..m */
    size_t need = m; /* primes needed */
    double limit;
    if (need < 6) limit = 15.0;
    else {
        double dn = (double)need;
        limit = dn * (log(dn) + log(log(dn))) + 10.0;
    }
    size_t L = (size_t)limit + 1;
    unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
    free(A387173_dig);
    A387173_dig = (uint32_t *)malloc((m + 1) * sizeof(uint32_t));
    A387173_dig[0] = 1;
    long double s = 0.0L;
    size_t k = 0;
    for (size_t i = 2; i <= L && k < need; i++) {
        if (comp[i]) continue;
        for (size_t j = i * i; j <= L; j += i) comp[j] = 1;
        s += log10l((long double)i);
        k++;
        A387173_dig[k] = (uint32_t)floorl(s) + 1;
    }
    free(comp);
    A387173_cnt = m + 1;
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n + 1;
    if (A387173_cnt <= m) {
        size_t cap = A387173_cnt ? A387173_cnt * 2 : 64;
        while (cap <= m) cap *= 2;
        A387173_build(cap);
    }
    return (seq_t)(A387173_dig[m] - A387173_dig[(size_t)n]);
}
