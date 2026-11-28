/*
 * A098869  Where A098018(k)=n.
 * https://oeis.org/A098869
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that A098018(k) = n, where A098018(k) =
 *            Sum_{d|k, d>=2} mu(d-1); computed by a doubling sieve and a
 *            first-occurrence scan
 * Range:     u8 n <= 4, u16 n <= 14, u32 n <= 32, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 32 terms through n = 32 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define A098869_MAXN 1024

static uint64_t A098869_first[A098869_MAXN];
static uint64_t A098869_limit = 0;

static void A098869_build(uint64_t limit)
{
    int8_t *mu = (int8_t *)malloc((size_t)limit + 1);
    uint8_t *comp = (uint8_t *)calloc((size_t)limit + 1, 1);
    int16_t *val = (int16_t *)calloc((size_t)limit + 1, sizeof(int16_t));
    if (!mu || !comp || !val) abort();
    for (uint64_t i = 0; i <= limit; i++) mu[i] = 1;
    mu[0] = 0;
    for (uint64_t p = 2; p <= limit; p++) {
        if (comp[p]) continue;
        for (uint64_t j = p; j <= limit; j += p) {
            if (j > p) comp[j] = 1;
            mu[j] = (int8_t)(-mu[j]);
        }
        if (p <= limit / p) {
            uint64_t q = p * p;
            for (uint64_t j = q; j <= limit; j += q) mu[j] = 0;
        }
    }
    for (uint64_t d = 2; d <= limit; d++) {
        int8_t m = mu[d - 1];
        if (!m) continue;
        for (uint64_t j = d; j <= limit; j += d) val[j] = (int16_t)(val[j] + m);
    }
    for (int i = 0; i < A098869_MAXN; i++) A098869_first[i] = 0;
    for (uint64_t k = 1; k <= limit; k++) {
        int v = val[k];
        if (v >= 1 && v < A098869_MAXN && A098869_first[v] == 0)
            A098869_first[v] = k;
    }
    free(mu);
    free(comp);
    free(val);
    A098869_limit = limit;
}

seq_t a(idx_t n)
{
    if (n < 1 || n >= A098869_MAXN) return 0;
    if (A098869_limit == 0) A098869_build((uint64_t)1 << 20);
    while (A098869_first[n] == 0) {
        if (A098869_limit >= ((uint64_t)1 << 33)) return 0;
        A098869_build(A098869_limit * 2);
    }
    return (seq_t)A098869_first[n];
}
