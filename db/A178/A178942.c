/*
 * A178942  a(1) = 3; for n >= 2, a(n) is the smallest prime q > a(n-1) such
 *          that, for the previous prime p and the following prime r, the
 *          fraction (q-p)/(r-q) has denominator equal to A001223(n)/2 (or 0,
 *          if no such prime exists).
 * https://oeis.org/A178942
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=3; a(n) = least prime q > a(n-1) with p=prevprime(q),
 *            r=nextprime(q), denominator of (q-p)/(r-q) in lowest terms equal
 *            to A001223(n)/2; computed by sieve and search
 * Range:     u8 n <= 21, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static uint64_t *a178942_P = NULL;
static size_t a178942_cnt = 0;
static uint64_t a178942_lim = 0;

static void a178942_grow(void)
{
    uint64_t lim = a178942_lim ? a178942_lim * 2 : 4096;
    unsigned char *comp = (unsigned char *)malloc((size_t)lim + 1);
    if (!comp) return;
    memset(comp, 0, (size_t)lim + 1);
    size_t c = 0;
    uint64_t i, j;
    for (i = 2; i <= lim; i++) {
        if (!comp[i]) {
            c++;
            if (i * i <= lim)
                for (j = i * i; j <= lim; j += i) comp[j] = 1;
        }
    }
    uint64_t *arr = (uint64_t *)malloc(c * sizeof(uint64_t));
    if (!arr) { free(comp); return; }
    size_t k = 0;
    for (i = 2; i <= lim; i++)
        if (!comp[i]) arr[k++] = i;
    free(comp);
    free(a178942_P);
    a178942_P = arr;
    a178942_cnt = c;
    a178942_lim = lim;
}

static uint64_t a178942_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static uint64_t *a178942_vals = NULL;
static size_t a178942_have = 0;   /* terms computed */
static size_t a178942_cap = 0;
static size_t a178942_pos = 1;    /* prime index of last term (3 = P[1]) */

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    size_t N = (size_t)n;
    if (N > a178942_cap) {
        size_t nc = a178942_cap ? a178942_cap * 2 : 64;
        while (nc < N) nc *= 2;
        uint64_t *nv = (uint64_t *)realloc(a178942_vals, nc * sizeof(uint64_t));
        if (!nv) return (seq_t)0;
        a178942_vals = nv;
        a178942_cap = nc;
    }
    while (a178942_have < N) {
        size_t m = a178942_have + 1;
        if (m == 1) {
            while (a178942_cnt < 4) a178942_grow();
            a178942_vals[0] = 3;
            a178942_pos = 1;
            a178942_have = 1;
            continue;
        }
        while (a178942_cnt < m + 2) a178942_grow();
        uint64_t target = (a178942_P[m] - a178942_P[m - 1]) / 2;
        size_t i = a178942_pos + 1;
        for (;; i++) {
            while (i + 1 >= a178942_cnt) a178942_grow();
            uint64_t p = a178942_P[i - 1], q = a178942_P[i], r = a178942_P[i + 1];
            uint64_t num = q - p, den = r - q;
            uint64_t g = a178942_gcd(num, den);
            if (den / g == target) break;
        }
        a178942_pos = i;
        a178942_vals[m - 1] = a178942_P[i];
        a178942_have = m;
    }
    return (seq_t)a178942_vals[N - 1];
}
