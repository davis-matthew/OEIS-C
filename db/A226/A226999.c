/*
 * A226999  Inverse Euler transform of A005169 (fountains of coins).
 * https://oeis.org/A226999
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   G005169(x) = Product_{n>=1} 1/(1-x^n)^a(n). With c(k) =
 *            k*A005169(k) - Sum_{j=1..k-1} c(j)*A005169(k-j) we have a(n) =
 *            (1/n) * Sum_{d|n} mu(n/d)*c(d). This is computed modulo many
 *            31-bit primes and the exact value is rebuilt by CRT (Garner),
 *            using the bound a(n) <= A005169(n) < 2^(0.82n+16)
 * Range:     u8 n <= 15, u16 n <= 26, u32 n <= 47, u64 n <= 88, u128 n <= 170,
 *            big any n
 * Validated: full, pass, 4178 terms through n = 4178 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t g_B = 0;          /* b residues valid for indices 0..g_B */
static idx_t g_C = 0;          /* c residues valid for indices 1..g_C */
static size_t g_np = 0;
static uint32_t *g_p = NULL;
static uint32_t **g_b = NULL, **g_c = NULL;

static uint64_t A226999_pw(uint64_t b, uint64_t e, uint64_t m) {
    uint64_t r = 1 % m;
    b %= m;
    while (e) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

static bool A226999_isprime32(uint32_t x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (uint32_t d = 3; (uint64_t)d * d <= x; d += 2)
        if (x % d == 0) return false;
    return true;
}

static size_t A226999_primes_needed(idx_t n) {
    uint64_t bits = (uint64_t)n * 82 / 100 + 16;
    return (size_t)(bits / 30 + 2);
}

/* A005169(0..N) modulo P (fountain recurrence, ring buffer of prefix sums) */
static void A226999_compute_b(uint32_t P, idx_t N, uint32_t *out) {
    idx_t K = 1;
    while (K * (K - 1) / 2 <= N) K++;
    idx_t R = K + 1, W = K + 1;
    uint32_t *S = (uint32_t *)calloc((size_t)(R * W), sizeof(uint32_t));
    for (idx_t j = 0; j <= N; j++) {
        uint32_t *row = S + (j % R) * W;
        row[0] = 0;
        for (idx_t p = 1; p <= K; p++) {
            uint32_t f;
            if (p > j) f = 0;
            else if (p == j) f = 1 % P;
            else {
                idx_t c = (p + 1 < K) ? p + 1 : K;
                f = S[((j - p) % R) * W + c];
            }
            uint32_t v = row[p - 1] + f;
            if (v >= P) v -= P;
            row[p] = v;
        }
        out[j] = (j == 0) ? 1 % P : row[1];
    }
    free(S);
}

static void A226999_extend_c(size_t i, idx_t from, idx_t to) {
    uint64_t P = g_p[i];
    const uint32_t *b = g_b[i];
    uint32_t *c = g_c[i];
    for (idx_t k = from + 1; k <= to; k++) {
        unsigned __int128 acc = 0;
        for (idx_t j = 1; j < k; j++) acc += (uint64_t)c[j] * b[k - j];
        uint64_t s = (uint64_t)(acc % P);
        uint64_t v = (k % P) * b[k] % P;
        c[k] = (uint32_t)((v + P - s) % P);
    }
}

static void A226999_ensure(idx_t n) {
    if (n <= g_C) return;
    idx_t T = n;
    if (T > g_B) {
        idx_t nb = T;
        if (2 * g_B > nb) nb = 2 * g_B;
        for (size_t i = 0; i < g_np; i++) {
            free(g_b[i]);
            g_b[i] = (uint32_t *)malloc((size_t)(nb + 1) * sizeof(uint32_t));
            A226999_compute_b(g_p[i], nb, g_b[i]);
            g_c[i] = (uint32_t *)realloc(g_c[i], (size_t)(nb + 1) * sizeof(uint32_t));
        }
        g_B = nb;
    }
    for (size_t i = 0; i < g_np; i++) A226999_extend_c(i, g_C, T);
    size_t need = A226999_primes_needed(T);
    if (need > g_np) {
        g_p = (uint32_t *)realloc(g_p, need * sizeof(uint32_t));
        g_b = (uint32_t **)realloc(g_b, need * sizeof(uint32_t *));
        g_c = (uint32_t **)realloc(g_c, need * sizeof(uint32_t *));
        while (g_np < need) {
            uint32_t cand = (g_np == 0) ? 2147483647u : g_p[g_np - 1] - 2;
            while (!A226999_isprime32(cand)) cand -= 2;
            size_t i = g_np;
            g_p[i] = cand;
            g_b[i] = (uint32_t *)malloc((size_t)(g_B + 1) * sizeof(uint32_t));
            A226999_compute_b(cand, g_B, g_b[i]);
            g_c[i] = (uint32_t *)malloc((size_t)(g_B + 1) * sizeof(uint32_t));
            g_c[i][0] = 0;
            g_np++;
            A226999_extend_c(i, 0, T);
        }
    }
    g_C = T;
}

static int A226999_mu(uint64_t m) {
    int r = 1;
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            m /= d;
            if (m % d == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

seq_t a(idx_t n) {
    A226999_ensure(n);
    size_t m = A226999_primes_needed(n);

    /* divisors d of n with mu(n/d) != 0 */
    size_t nd = 0, capd = 16;
    idx_t *dv = (idx_t *)malloc(capd * sizeof(idx_t));
    int *mv = (int *)malloc(capd * sizeof(int));
    for (idx_t d = 1; d <= n; d++) {
        if (n % d) continue;
        int mu = A226999_mu((uint64_t)(n / d));
        if (mu == 0) continue;
        if (nd == capd) {
            capd *= 2;
            dv = (idx_t *)realloc(dv, capd * sizeof(idx_t));
            mv = (int *)realloc(mv, capd * sizeof(int));
        }
        dv[nd] = d;
        mv[nd] = mu;
        nd++;
    }

    uint64_t *v = (uint64_t *)malloc(m * sizeof(uint64_t));
    for (size_t i = 0; i < m; i++) {
        uint64_t P = g_p[i];
        const uint32_t *c = g_c[i];
        uint64_t s = 0;
        for (size_t t = 0; t < nd; t++) {
            uint64_t x = c[dv[t]];
            if (mv[t] > 0) s += x;
            else s += P - x;
            if (s >= P) s -= P;
        }
        uint64_t r = s * A226999_pw((uint64_t)(n % P), P - 2, P) % P;
        /* Garner step */
        uint64_t t = 0, pr = 1 % P;
        for (size_t k = i; k-- > 0;) t = (t * g_p[k] + v[k]) % P;
        for (size_t k = 0; k < i; k++) pr = pr * g_p[k] % P;
        uint64_t diff = (r + P - t) % P;
        v[i] = diff * A226999_pw(pr, P - 2, P) % P;
    }

    seq_t x = 0;
    for (size_t i = m; i-- > 0;) {
        x = x * (seq_t)(uint64_t)g_p[i] + (seq_t)v[i];
    }
    free(v);
    free(dv);
    free(mv);
    return x;
}
