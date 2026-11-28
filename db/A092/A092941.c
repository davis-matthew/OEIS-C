/*
 * A092941  Duplicate of A075393.
 * https://oeis.org/A092941
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = n-th positive k with A002034(k) not dividing k (A075393);
 *            computed by a smallest-prime-factor sieve plus Kempner numbers,
 *            doubling the limit as needed
 * Range:     i8 n <= 9, i16 n <= 19, i32 n <= 19, i64 n <= 19, i128 n <= 19,
 *            big any n
 * Validated: partial, pass, 19 terms through n = 19 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

static uint32_t *A092941_terms = 0;
static size_t A092941_cnt = 0;
static unsigned long long A092941_lim = 0;

static unsigned long long A092941_kemp_pp(unsigned long long p, unsigned e) {
    unsigned long long m = 0;
    unsigned c = 0;
    while (c < e) {
        m += p;
        unsigned long long t = m;
        while (t % p == 0) { t /= p; c++; }
    }
    return m;
}

static void A092941_build(unsigned long long L) {
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint32_t *res = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)L + 1));
    unsigned long long i, j;
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= L; j += i) if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    free(A092941_terms);
    A092941_terms = res;
    A092941_cnt = 0;
    for (i = 1; i <= L; i++) {
        unsigned long long t = i, s = 1;
        while (t > 1) {
            unsigned long long p = spf[t];
            unsigned e = 0;
            while (t % p == 0) { t /= p; e++; }
            unsigned long long m = (e == 1) ? p : A092941_kemp_pp(p, e);
            if (m > s) s = m;
        }
        if (i % s != 0) A092941_terms[A092941_cnt++] = (uint32_t)i;
    }
    free(spf);
    A092941_lim = L;
}

seq_t a(idx_t n) {
    if (A092941_lim == 0) A092941_build(4096);
    while ((unsigned long long)n > A092941_cnt) A092941_build(A092941_lim * 2);
    return (seq_t)A092941_terms[(size_t)(n - 1)];
}
