/*
 * A327905  FDH numbers of pairwise coprime sets.
 * https://oeis.org/A327905
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number m whose FDH-set {y_1..y_k} (m = prod f(y_i),
 *            f = A050376) is pairwise coprime, with k=1 allowed only for {1};
 *            computed by sieve with doubling limit
 * Range:     u8 n <= 63, u16 n <= 63, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint64_t *fdh_res = NULL;
static size_t fdh_cnt = 0;
static uint64_t fdh_lim = 0;

static uint64_t fdh_gcd(uint64_t a, uint64_t b) {
    while (b) { uint64_t t = a % b; a = b; b = t; }
    return a;
}

static void fdh_build(uint64_t L) {
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *fdi = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t *res = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L / 2 + 2));
    size_t cnt = 0;
    uint64_t i, j;
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    /* index FD primes */
    uint32_t rank = 0;
    for (i = 2; i <= L; i++) {
        uint64_t m = i, p = spf[i];
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (m == 1 && (e & (e - 1)) == 0) fdi[i] = ++rank;
    }
    for (i = 2; i <= L; i++) {
        uint64_t m = i;
        uint64_t idx[64];
        int k = 0;
        while (m > 1) {
            uint64_t p = spf[m];
            unsigned e = 0;
            while (m % p == 0) { m /= p; e++; }
            uint64_t v = p;
            while (e) {
                if (e & 1) idx[k++] = fdi[v];
                e >>= 1;
                if (e) v = v * v;
            }
        }
        bool ok = true;
        if (k == 1) ok = (idx[0] == 1);
        else {
            int x, y;
            for (x = 0; x < k && ok; x++)
                for (y = x + 1; y < k; y++)
                    if (fdh_gcd(idx[x], idx[y]) != 1) { ok = false; break; }
        }
        if (ok) res[cnt++] = i;
    }
    free(spf);
    free(fdi);
    free(fdh_res);
    fdh_res = res;
    fdh_cnt = cnt;
    fdh_lim = L;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (fdh_lim == 0) fdh_build(4096);
    while ((uint64_t)fdh_cnt < (uint64_t)n) fdh_build(fdh_lim * 2);
    return (seq_t)fdh_res[(size_t)n - 1];
}
