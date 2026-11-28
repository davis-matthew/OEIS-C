/*
 * A376839  a(1) = 1. For n > 1 if A007947(a(n-1)) is in A002110, a(n) is the
 *          smallest prime not already a term. Otherwise a(n) is the least
 *          novel multiple of the smallest non divisor prime of a(n-1).
 * https://oeis.org/A376839
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1)=1; for n>1, if rad(a(n-1)) is in A002110 then a(n) = least
 *            prime not already a term; otherwise a(n) = least novel multiple
 *            of the smallest prime not dividing a(n-1). Computed by direct
 *            simulation
 * Range:     u8 n <= 215, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t *s_terms = NULL;
static size_t s_cnt = 0, s_cap = 0;
static uint64_t *s_tab = NULL;
static size_t s_tsize = 0, s_tcnt = 0;
static uint64_t s_kptr[256];
static uint64_t s_nextp = 2;
static int s_init = 0;

static size_t s_hash(uint64_t x, size_t mask) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL; x ^= x >> 33;
    return (size_t)x & mask;
}

static int s_has(uint64_t v) {
    size_t mask = s_tsize - 1, i = s_hash(v, mask);
    while (s_tab[i]) {
        if (s_tab[i] == v) return 1;
        i = (i + 1) & mask;
    }
    return 0;
}

static void s_raw_insert(uint64_t v) {
    size_t mask = s_tsize - 1, i = s_hash(v, mask);
    while (s_tab[i]) i = (i + 1) & mask;
    s_tab[i] = v;
}

static void s_insert(uint64_t v) {
    if ((s_tcnt + 1) * 2 > s_tsize) {
        size_t old = s_tsize, j;
        uint64_t *ot = s_tab;
        s_tsize = old ? old * 2 : 1024;
        s_tab = (uint64_t *)calloc(s_tsize, sizeof(uint64_t));
        for (j = 0; j < old; j++) if (ot[j]) s_raw_insert(ot[j]);
        free(ot);
    }
    s_raw_insert(v);
    s_tcnt++;
}

static int s_isprime(uint64_t p) {
    uint64_t d;
    if (p < 2) return 0;
    for (d = 2; d * d <= p; d++) if (p % d == 0) return 0;
    return 1;
}

static uint64_t s_nextprime_after(uint64_t p) {
    p++;
    while (!s_isprime(p)) p++;
    return p;
}

static int s_rad_primorial(uint64_t m) {
    uint64_t p = 2;
    while (m > 1) {
        if (m % p) return 0;
        while (m % p == 0) m /= p;
        p = s_nextprime_after(p);
    }
    return 1;
}

static void s_push(uint64_t v) {
    if (s_cnt == s_cap) {
        s_cap = s_cap ? s_cap * 2 : 1024;
        s_terms = (uint64_t *)realloc(s_terms, s_cap * sizeof(uint64_t));
    }
    s_terms[s_cnt++] = v;
    s_insert(v);
}

seq_t a(idx_t n) {
    if (!s_init) {
        int i;
        s_init = 1;
        for (i = 0; i < 256; i++) s_kptr[i] = 1;
        s_push(1);
    }
    while (s_cnt < (size_t)n) {
        uint64_t prev = s_terms[s_cnt - 1], v;
        if (s_rad_primorial(prev)) {
            while (s_has(s_nextp)) s_nextp = s_nextprime_after(s_nextp);
            v = s_nextp;
        } else {
            uint64_t p = 2;
            while (prev % p == 0) p = s_nextprime_after(p);
            while (s_has(p * s_kptr[p])) s_kptr[p]++;
            v = p * s_kptr[p];
        }
        s_push(v);
    }
    return (seq_t)s_terms[(size_t)n - 1];
}
