/*
 * A162188  Numbers k such that A001223(k) > A000005(k).
 * https://oeis.org/A162188
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = n-th k such that A001223(k) > A000005(k), i.e.
 *            prime(k+1)-prime(k) > d(k); found by a linear scan with a prime
 *            sieve
 * Range:     u8 n <= 109, u16 n <= 5000, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a162188_pr = NULL;
static size_t a162188_pcnt = 0;
static uint64_t a162188_plim = 0;

static void a162188_build(size_t need)
{
    uint64_t lim = a162188_plim ? a162188_plim : 1024;
    while (a162188_pcnt < need) {
        if (a162188_plim) lim = a162188_plim * 2;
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
        free(a162188_pr);
        a162188_pr = arr;
        a162188_pcnt = cnt;
        a162188_plim = lim;
    }
}

static uint64_t a162188_tau(uint64_t m)
{
    uint64_t r = 1, p;
    for (p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            r *= (e + 1);
        }
    }
    if (m > 1) r *= 2;
    return r;
}

static uint64_t *a162188_terms = NULL;
static size_t a162188_tcnt = 0, a162188_tcap = 0;
static uint64_t a162188_scanned = 0;

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    while (a162188_tcnt < (size_t)n) {
        uint64_t k = a162188_scanned + 1;
        if (a162188_pcnt < (size_t)k + 1) {
            a162188_build((size_t)k + 1 + 1024);
            if (a162188_pcnt < (size_t)k + 1) return (seq_t)0;
        }
        uint64_t gap = a162188_pr[k] - a162188_pr[k - 1];
        if (gap > a162188_tau(k)) {
            if (a162188_tcnt == a162188_tcap) {
                size_t nc = a162188_tcap ? a162188_tcap * 2 : 1024;
                uint64_t *t = (uint64_t *)realloc(a162188_terms, nc * sizeof(uint64_t));
                if (!t) return (seq_t)0;
                a162188_terms = t;
                a162188_tcap = nc;
            }
            a162188_terms[a162188_tcnt++] = k;
        }
        a162188_scanned = k;
    }
    return (seq_t)a162188_terms[n - 1];
}
