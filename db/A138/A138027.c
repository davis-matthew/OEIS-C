/*
 * A138027  Numbers k where A121561(k) = 4.
 * https://oeis.org/A138027
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A121561(k) = 4; k = p + r where p is the
 *            largest prime <= k and A121561(r) = 3. Computed by a segmented
 *            prime sieve scanning consecutive prime gaps (results cached)
 * Range:     u8 none, u16 none, u32 n <= 100148, u64 n <= 100148,
 *            u128 n <= 100148, big any n
 * Validated: full, pass, 100148 terms through n = 100148 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

#define A138027_SMALL 8192
#define A138027_SEG (1u << 18)

static unsigned char a138027_good[A138027_SMALL + 1];
static int a138027_init = 0;
static unsigned a138027_minr = 0;

static uint64_t *a138027_terms = NULL;
static size_t a138027_nterms = 0, a138027_cap = 0;
static uint64_t a138027_lo = 3, a138027_prev = 2;

static uint32_t *a138027_bp = NULL;
static size_t a138027_bpn = 0;
static uint64_t a138027_blimit = 0;

static void a138027_build_small(void) {
    static unsigned lp[A138027_SMALL + 1];
    static unsigned char comp[A138027_SMALL + 1];
    unsigned i, j;
    for (i = 2; i <= A138027_SMALL; i++) {
        if (!comp[i]) for (j = i * 2; j <= A138027_SMALL; j += i) comp[j] = 1;
    }
    lp[0] = lp[1] = 0;
    for (i = 2; i <= A138027_SMALL; i++) lp[i] = comp[i] ? lp[i - 1] : i;
    for (i = 0; i <= A138027_SMALL; i++) {
        unsigned m = i, steps = 0;
        while (m > 1) { m -= lp[m]; steps++; }
        a138027_good[i] = (steps == 3);
        if (a138027_good[i] && a138027_minr == 0) a138027_minr = i;
    }
    a138027_init = 1;
}

static void a138027_build_bp(uint64_t limit) {
    size_t i, j;
    unsigned char *c = (unsigned char *)calloc((size_t)limit + 1, 1);
    size_t cnt = 0;
    free(a138027_bp);
    a138027_bp = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)limit / 2 + 16));
    for (i = 2; i <= limit; i++) {
        if (!c[i]) {
            a138027_bp[cnt++] = (uint32_t)i;
            for (j = i * i; j <= limit; j += i) c[j] = 1;
        }
    }
    free(c);
    a138027_bpn = cnt;
    a138027_blimit = limit;
}

static void a138027_push(uint64_t v) {
    if (a138027_nterms == a138027_cap) {
        a138027_cap = a138027_cap ? a138027_cap * 2 : 1024;
        a138027_terms = (uint64_t *)realloc(a138027_terms, a138027_cap * sizeof(uint64_t));
    }
    a138027_terms[a138027_nterms++] = v;
}

static void a138027_segment(void) {
    static unsigned char comp[A138027_SEG];
    uint64_t lo = a138027_lo;
    uint64_t hi = lo + 2ull * A138027_SEG;
    uint64_t need = 1;
    size_t k, i;
    while (need * need <= hi) need++;
    if (need > a138027_blimit) a138027_build_bp(need * 2 > 100000 ? need * 2 : 100000);
    for (i = 0; i < A138027_SEG; i++) comp[i] = 0;
    for (k = 1; k < a138027_bpn; k++) {
        uint64_t p = a138027_bp[k];
        uint64_t s, idx;
        if (p * p >= hi) break;
        s = p * p;
        if (s < lo) {
            s = ((lo + p - 1) / p) * p;
            if ((s & 1) == 0) s += p;
        }
        for (idx = (s - lo) / 2; idx < A138027_SEG; idx += p) comp[idx] = 1;
    }
    for (i = 0; i < A138027_SEG; i++) {
        if (!comp[i]) {
            uint64_t q = lo + 2 * (uint64_t)i;
            uint64_t prev = a138027_prev;
            uint64_t gap = q - prev;
            if (gap > a138027_minr && prev >= 3) {
                uint64_t r;
                uint64_t top = gap - 1;
                if (top > A138027_SMALL) top = A138027_SMALL;
                for (r = a138027_minr; r <= top; r++)
                    if (a138027_good[r]) a138027_push(prev + r);
            }
            a138027_prev = q;
        }
    }
    a138027_lo = hi;
}

seq_t a(idx_t n) {
    if (!a138027_init) a138027_build_small();
    while (a138027_nterms < (size_t)n) a138027_segment();
    return (seq_t)a138027_terms[(size_t)n - 1];
}
