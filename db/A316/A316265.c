/*
 * A316265  FDH numbers of strict integer partitions with prime parts.
 * https://oeis.org/A316265
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th smallest product of distinct Fermi-Dirac primes f(p)
 *            = A050376(p) over primes p (a(1)=1, empty product); computed by
 *            search: enumerate subset products <= limit, sort, double limit
 *            until enough terms
 * Range:     u8 n <= 43, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef unsigned long long u64_t;

static u64_t *g_allowed = NULL;
static size_t g_nallowed = 0;
static u64_t *g_res = NULL;
static size_t g_nres = 0, g_capres = 0;
static u64_t g_limit = 0;

static int cmp_u64(const void *x, const void *y) {
    u64_t a1 = *(const u64_t *)x, b1 = *(const u64_t *)y;
    return (a1 > b1) - (a1 < b1);
}

static void push_res(u64_t v) {
    if (g_nres == g_capres) {
        g_capres = g_capres ? g_capres * 2 : 1024;
        g_res = (u64_t *)realloc(g_res, g_capres * sizeof(u64_t));
    }
    g_res[g_nres++] = v;
}

static void gen(size_t idx, u64_t prod) {
    push_res(prod);
    for (size_t j = idx; j < g_nallowed; j++) {
        u64_t f = g_allowed[j];
        if (prod > g_limit / f) break;
        gen(j + 1, prod * f);
    }
}

static bool small_is_prime(u64_t x, const unsigned char *comp) {
    return x >= 2 && !comp[x];
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    u64_t L = 64;
    for (;;) {
        /* sieve */
        unsigned char *comp = (unsigned char *)calloc((size_t)L + 2, 1);
        for (u64_t i = 2; i * i <= L; i++)
            if (!comp[i])
                for (u64_t j = i * i; j <= L; j += i) comp[j] = 1;
        /* Fermi-Dirac primes <= L */
        size_t cap = 1024, cnt = 0;
        u64_t *fd = (u64_t *)malloc(cap * sizeof(u64_t));
        for (u64_t p = 2; p <= L; p++) {
            if (comp[p]) continue;
            u64_t q = p;
            for (;;) {
                if (cnt == cap) { cap *= 2; fd = (u64_t *)realloc(fd, cap * sizeof(u64_t)); }
                fd[cnt++] = q;
                if (q > L / q) break;
                q = q * q;
            }
        }
        qsort(fd, cnt, sizeof(u64_t), cmp_u64);
        /* allowed: FD primes whose 1-based index is prime */
        g_allowed = (u64_t *)malloc((cnt + 1) * sizeof(u64_t));
        g_nallowed = 0;
        for (size_t i = 0; i < cnt; i++) {
            u64_t idxv = (u64_t)i + 1;
            if (idxv <= L && small_is_prime(idxv, comp))
                g_allowed[g_nallowed++] = fd[i];
        }
        free(fd);
        free(comp);
        g_limit = L;
        g_nres = 0;
        gen(0, 1);
        free(g_allowed);
        g_allowed = NULL;
        if ((u64_t)g_nres >= (u64_t)n) {
            qsort(g_res, g_nres, sizeof(u64_t), cmp_u64);
            u64_t r = g_res[(size_t)n - 1];
            free(g_res);
            g_res = NULL; g_nres = 0; g_capres = 0;
            return (seq_t)r;
        }
        if (L > ((u64_t)1 << 40)) {
            free(g_res);
            g_res = NULL; g_nres = 0; g_capres = 0;
            return (seq_t)0;
        }
        L *= 4;
    }
}
