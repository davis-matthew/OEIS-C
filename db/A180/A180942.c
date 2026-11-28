/*
 * A180942  Odd composite numbers m for which A000111(m) == (-1)^( (m-1)/2 )
 *          (mod m).
 * https://oeis.org/A180942
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search over odd composite m, keeping m when A000111(m) ==
 *            (-1)^((m-1)/2) (mod m). For a prime p | m, Kummer's congruences
 *            give E_m == (-1)^((m-n1)/2) * E_{n1} (mod p), where n1 = m mod
 *            (p-1) <= sqrt(m). Exact E_n for n <= sqrt(m) come from Seidel's
 *            boustrophedon in multiprecision. For p^e || m wi...
 * Range:     u8 n <= 1, u16 n <= 20, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

static uint32_t *sc_spf = NULL;
static uint64_t sc_lim = 0;
static uint32_t **sc_E = NULL;
static uint32_t *sc_Elen = NULL;
static uint64_t sc_K = 0;

static uint64_t sc_powm(uint64_t b, uint64_t e, uint64_t m)
{
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static void sc_build_E(uint64_t K)
{
    uint64_t k, j, i, bl = 0, t = K, Lmax, used, w;
    uint32_t *prev, *cur;
    if (sc_E) {
        for (k = 0; k <= sc_K; k++) free(sc_E[k]);
        free(sc_E);
        free(sc_Elen);
    }
    while (t) { bl++; t >>= 1; }
    Lmax = (K * (bl + 1)) / 32 + 4;
    prev = (uint32_t *)calloc((size_t)((K + 2) * Lmax), sizeof(uint32_t));
    cur = (uint32_t *)calloc((size_t)((K + 2) * Lmax), sizeof(uint32_t));
    sc_E = (uint32_t **)malloc(sizeof(uint32_t *) * (size_t)(K + 1));
    sc_Elen = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)(K + 1));
    prev[0] = 1;
    used = 1;
    sc_E[0] = (uint32_t *)malloc(sizeof(uint32_t));
    sc_E[0][0] = 1;
    sc_Elen[0] = 1;
    for (k = 1; k <= K; k++) {
        uint32_t *tmp, *dst;
        w = used + 1;
        if (w > Lmax) w = Lmax;
        for (i = 0; i < w; i++) cur[i] = 0;
        for (j = 1; j <= k; j++) {
            uint32_t *c = cur + j * Lmax, *c0 = cur + (j - 1) * Lmax;
            uint32_t *pv = prev + (k - j) * Lmax;
            uint64_t carry = 0;
            for (i = 0; i < w; i++) {
                uint64_t s = (uint64_t)c0[i] + pv[i] + carry;
                c[i] = (uint32_t)s;
                carry = s >> 32;
            }
        }
        dst = cur + k * Lmax;
        used = w;
        while (used > 1 && dst[used - 1] == 0) used--;
        sc_E[k] = (uint32_t *)malloc(sizeof(uint32_t) * (size_t)used);
        for (i = 0; i < used; i++) sc_E[k][i] = dst[i];
        sc_Elen[k] = (uint32_t)used;
        tmp = prev; prev = cur; cur = tmp;
    }
    free(prev);
    free(cur);
    sc_K = K;
}

static uint64_t sc_Emod(uint64_t n, uint64_t p)
{
    uint64_t r = 0;
    uint32_t i = sc_Elen[n];
    while (i > 0) {
        i--;
        r = ((r << 32) | sc_E[n][i]) % p;
    }
    return r;
}

static int sc_test(uint64_t m)
{
    uint64_t pr[32];
    int ex[32];
    int np = 0, i;
    uint64_t x = m;
    while (x > 1) {
        uint64_t p = sc_spf[x];
        x /= p;
        if (np > 0 && pr[np - 1] == p) ex[np - 1]++;
        else { pr[np] = p; ex[np] = 1; np++; }
    }
    for (i = 0; i < np; i++) {
        uint64_t p = pr[i];
        uint64_t n1 = m % (p - 1);
        uint64_t v = sc_Emod(n1, p);
        uint64_t tg = (((n1 - 1) / 2) & 1) ? p - 1 : 1;
        if (v != tg) return 0;
    }
    for (i = 0; i < np; i++) {
        if (ex[i] >= 2) {
            uint64_t p = pr[i], P = 1, phi, e, S = 0, j, c;
            int k;
            for (k = 0; k < ex[i]; k++) P *= p;
            phi = P / p * (p - 1);
            e = m % phi;
            for (j = 1; j < P; j++) {
                uint64_t t;
                if (j % p == 0) continue;
                t = sc_powm(j, e, P);
                if (j & 1) S = (S + P - t) % P;
                else S = (S + t) % P;
            }
            c = sc_powm(2, e, P) * S % P;
            if (c != P - 1) return 0;
        }
    }
    return 1;
}

static uint64_t *sc_terms = NULL;
static size_t sc_cnt = 0, sc_cap = 0;
static uint64_t sc_next = 3;

static void sc_grow(void)
{
    uint64_t lim = sc_lim * 2, i, j, K;
    if (lim < 131072) lim = 131072;
    if (sc_spf) free(sc_spf);
    sc_spf = (uint32_t *)calloc((size_t)(lim + 1), sizeof(uint32_t));
    for (i = 2; i <= lim; i++) {
        if (sc_spf[i] == 0) {
            sc_spf[i] = (uint32_t)i;
            for (j = i * i; j <= lim; j += i)
                if (sc_spf[j] == 0) sc_spf[j] = (uint32_t)i;
        }
    }
    sc_lim = lim;
    K = 1;
    while ((K + 1) * (K + 1) <= lim) K++;
    K += 2;
    sc_build_E(K);
}

seq_t a(idx_t n)
{
    while (sc_cnt < (size_t)n) {
        if (sc_next > sc_lim) sc_grow();
        while (sc_next <= sc_lim && sc_cnt < (size_t)n) {
            uint64_t m = sc_next;
            sc_next += 2;
            if (sc_spf[m] == m) continue;
            if (sc_test(m)) {
                if (sc_cnt == sc_cap) {
                    sc_cap = sc_cap ? sc_cap * 2 : 64;
                    sc_terms = (uint64_t *)realloc(sc_terms, sc_cap * sizeof(uint64_t));
                }
                sc_terms[sc_cnt++] = m;
            }
        }
    }
    return (seq_t)sc_terms[(size_t)n - 1];
}
